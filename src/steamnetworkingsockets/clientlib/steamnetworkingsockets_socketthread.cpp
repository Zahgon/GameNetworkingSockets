//====== Copyright Valve Corporation, All rights reserved. ====================
//
// Socket and service thread management for SteamNetworkingSockets.
//
// - Dealing with OS sockets, sending/receiving of UDP packets
// - Simulating network conditions such as fake lag/loss/reording/jitter
// - Managing the main service thread, polling efficiently
// - Dispatching received packets to the registered callbacks.
// - Support for wifi adapters that can send on both bands simultaneously
//
#include <thread>
#include <mutex>
#include <atomic>

#include "steamnetworkingsockets_lowlevel.h"
#include "steamnetworkingsockets_mock.h"
#include <tier0/platform_sockets.h>
#include "../steamnetworkingsockets_internal.h"
#include "../steamnetworkingsockets_thinker.h"
#include "steamnetworkingsockets_connections.h"
#include <vstdlib/random.h>
#include <tier1/utlpriorityqueue.h>
#include <tier1/utllinkedlist.h>
#include "crypto.h"
#include <tier0/valve_tracelogging.h>

#if IsPosix()
	#include <pthread.h>
	#include <sched.h>
	#include <sys/types.h>
	#if !IsNintendoSwitch()
		#include <sys/socket.h>
	#endif
	#ifdef STEAMNETWORKINGSOCKETS_ENABLE_RESOLVEHOSTNAME
		#include <netdb.h>
	#endif
#endif

#include <tier0/memdbgoff.h>

// Ugggggggggg MSVC VS2013 STL bug: try_lock_for doesn't actually respect the timeout, it always ends up using an infinite timeout.
// And even in 2015, the code is calling the timer to get current time, to convert a relative time to an absolute time, and then
// waiting until that absolute time, which then calls the timer again....and subtracts it back off....It's really bad. Just go
// directly to the underlying Win32 primitives.  Looks like the Visual Studio 2017 STL implementation is sane, though.
#if defined(_MSC_VER) && _MSC_VER < 1914
	// NOTE - we could implement our own mutex here.
	#error "std::recursive_timed_mutex doesn't work"
#endif

#ifdef _XBOX_ONE
	#include <combaseapi.h>
#endif

// Time low level send/recv calls and packet processing
//#define STEAMNETWORKINGSOCKETS_LOWLEVEL_TIME_SOCKET_CALLS

#include <tier0/memdbgon.h>

TRACELOGGING_DECLARE_PROVIDER( HTraceLogging_SteamNetworkingSockets );

TRACELOGGING_DEFINE_PROVIDER(
	HTraceLogging_SteamNetworkingSockets,
	"Valve.SteamNetworkingSockets",
	/* OLD GUID:               ( 0xb77d8a36, 0xef0c, 0x4976, 0x8d, 0x22, 0x08, 0xf9, 0x86, 0xf5, 0x6c, 0xfb ) */
	/* NEW hash-based guid: */ ( 0xd4e956eb, 0xde52, 0x57ac, 0xdc, 0xaa, 0x1f, 0x9b, 0xa1, 0x04, 0x17, 0xc8 )
);

#if IsTraceLoggingEnabled()
// We'll put up to N of the first bytes in ETW events for the low level send/recv event
constexpr int k_cbETWEventUDPPacketDataSize = 16;
#endif

#if defined(_WIN32) && (defined(__MINGW32__) || defined(__MINGW64__))
	// This one contains `_WSACMSGHDR` and friends in MinGW case (as opposed to `ws2def.h` for ordinary windows builds)
	#include <mswsock.h>
	#define cmsghdr WSACMSGHDR
	#define CMSGHDR WSACMSGHDR
	#define CMSG_FIRSTHDR WSA_CMSG_FIRSTHDR
	#define CMSG_NXTHDR WSA_CMSG_NXTHDR
#endif

#ifdef _WIN32
	// wincrypt.h defines CMSG_DATA as a CryptoAPI message-type constant (value 1),
	// completely unrelated to sockets.  Stomp it with the socket cmsg accessor so
	// we can use CMSG_DATA uniformly in this file without #ifdef _WIN32 everywhere.
	#undef CMSG_DATA
	#define CMSG_DATA WSA_CMSG_DATA
#endif

namespace SteamNetworkingSocketsLib {

constexpr int k_msMaxPollWait = 1000;

int g_cbUDPSocketBufferSize = 256*1024;

#if PlatformCanSendECN()
int g_nSendECNAuto = -1;
#endif

std::atomic<int> s_nLowLevelSupportRefCount(0);
static volatile bool s_bManualPollMode;

int ClassifyIP( const CIPAddress &ip )
{ __builtin_trap() /* STUB: not implemented */; }

int ClassifyIP( const SteamNetworkingIPAddr &ip )
{ __builtin_trap() /* STUB: not implemented */; }

// Try to guess if the route the specified address is probably "local".
// This is difficult to do in general.  We want something that mostly works.
//
// False positives: VPNs and IPv6 addresses that appear to be nearby but are not.
// False negatives: We can't always tell if a route is local.
bool IsRouteToAddressProbablyLocal( netadr_t addr )
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// Raw sockets
//
/////////////////////////////////////////////////////////////////////////////

static double s_flFakeRateLimit_Send_tokens;
static double s_flFakeRateLimit_Recv_tokens;
static SteamNetworkingMicroseconds s_usecFakeRateLimitBucketUpdateTime;

static void InitFakeRateLimit()
{ __builtin_trap() /* STUB: not implemented */; }

static void UpdateFakeRateLimitTokenBuckets( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

inline IRawUDPSocket::IRawUDPSocket() { __builtin_trap() /* STUB: not implemented */; }
inline IRawUDPSocket::~IRawUDPSocket() { __builtin_trap() /* STUB: not implemented */; }


// Perform gather-based send, on platform that doesn't have sendmsg
#ifdef PLATFORM_NO_SENDMSG
bool sendto_gather( int sockfd, int nChunks, const iovec *pChunks, sockaddr *pAddr, socklen_t addrSize )
{ __builtin_trap() /* STUB: not implemented */; }
#endif

class CRawUDPSocketImpl final : public IRawUDPSocket
{
public:
	STEAMNETWORKINGSOCKETS_DECLARE_CLASS_OPERATOR_NEW

	~CRawUDPSocketImpl()
	{ __builtin_trap() /* STUB: not implemented */; }

	/// Descriptor from the OS
	SOCKET m_socket;

	/// What address families are supported by this socket?
	int m_nAddressFamilies;

	/// Who to notify when we receive a packet on this socket.
	/// This is set to null when we are asked to close the socket.
	CRecvPacketCallback m_callback;

	#if defined( _WIN32 ) && PlatformSupportsRecvMsg()
		LPFN_WSARECVMSG m_pfnWSARecvMsg = nullptr;
	#endif

	#if PlatformSupportsRecvTOS()
		bool m_bWarnIfNoTOSCMsg = false;
	#endif

	// Implements IRawUDPSocket
	virtual bool BSendRawPacketGather( int nChunks, const iovec *pChunks, const netadr_t &adrTo, int ecn = -1 ) const override;
	virtual void Close() override;

	//// Send a packet, for really realz right now.  (No checking for fake loss or lag.)
	inline bool BReallySendRawPacket( int nChunks, const iovec *pChunks, const netadr_t &adrTo, int ecn ) const
	{ __builtin_trap() /* STUB: not implemented */; }

	void TracePkt( bool bSend, const netadr_t &adrRemote, int nChunks, const iovec *pChunks ) const
	{ __builtin_trap() /* STUB: not implemented */; }

	virtual void SetCallbackRecvPacket( CRecvPacketCallback callback ) override
	{ __builtin_trap() /* STUB: not implemented */; }

	#ifdef STEAMNETWORKINGSOCKETS_ENABLE_DUALWIFI
	CRawUDPSocketImpl *m_pDualWifiPartner = nullptr;
	virtual IRawUDPSocket *GetDualWifiSecondarySocket( int nEnableSetting ) override;
	#endif

private:

	void InternalAddToCleanupQueue();
};

/// We don't expect to have enough sockets, and open and close them frequently
/// enough, such that an occasional linear search will kill us.
static CUtlVector<CRawUDPSocketImpl *> s_vecRawSockets;

/// Are any sockets pending destruction?
static bool s_bRawSocketPendingDestruction;

class CPacketLagger;
struct CLaggedPacket final : public CPossibleOutOfOrderPacket
{
	// Store the info about the packet using RecvPktInfo_t, even if we are
	// queued to send.  m_info.m_usecNow will store the time when we
	// should be sent, while we are waiting
	RecvPktInfo_t m_info;

	// Linked list while we are in the CPacketLagger queue
	CLaggedPacket *m_pPrev = nullptr;
	CLaggedPacket *m_pNext = nullptr;
	CPacketLagger *m_pLaggerOwner = nullptr;

	// If we are really a CPossibleOutOfOrderPacket, and not just a
	// lagged packet, this is our wire sequence number
	int m_nWireSeqNum;

	// Packet payload data
	char m_pkt[ k_cbSteamNetworkingSocketsMaxUDPMsgLen ];

	// Constructor used when lagging a packet to simulate latency
	CLaggedPacket( CRawUDPSocketImpl *pSockOwner, const netadr_t &adrRemote, SteamNetworkingMicroseconds usecFlush, int cbPkt, uint8 tos )
	: CPossibleOutOfOrderPacket()
	, m_info{ m_pkt, cbPkt, usecFlush, adrRemote, false, tos, pSockOwner }
	, m_nWireSeqNum( -1 ) // Fake lag, not out-of-order correction
	{ __builtin_trap() /* STUB: not implemented */; }

	// Constructor used when queuing a packet for possible out-of-order correction handling
	CLaggedPacket( const RecvPktInfo_t &ctx, SteamNetworkingMicroseconds usecFlush, uint16 nWireSeqNum )
	: CPossibleOutOfOrderPacket()
	, m_info{ m_pkt, ctx.m_cbPkt, usecFlush, ctx.m_adrFrom, true, ctx.m_tos, ctx.m_pSock }
	, m_nWireSeqNum( nWireSeqNum )
	{ __builtin_trap() /* STUB: not implemented */; }

	// Upcast
	CRawUDPSocketImpl *SockOwner() const { __builtin_trap() /* STUB: not implemented */; }

	void Detach()
	{ __builtin_trap() /* STUB: not implemented */; }

private:

	// If we're in a packet lagger list, remove us
	void RemoveFromPacketLaggerList();

	// CPossibleOutOfOrderPacket override to do our derived class destruction
	virtual void DoDestroy() override
	{ __builtin_trap() /* STUB: not implemented */; }
};

/// Track packets that have fake lag applied and are pending to be sent/received
class CPacketLagger : private IThinker
{
public:
	~CPacketLagger() { __builtin_trap() /* STUB: not implemented */; }

	void LagPacket( CRawUDPSocketImpl *pSock, const netadr_t &adr, SteamNetworkingMicroseconds usecTime, int nChunks, const iovec *pChunks, uint8 tos )
	{ __builtin_trap() /* STUB: not implemented */; }

	/// Implements IThinker
	/// Periodic processing
	virtual void Think( SteamNetworkingMicroseconds usecNow ) override
	{ __builtin_trap() /* STUB: not implemented */; }

	/// Nuke everything
	void Clear()
	{ __builtin_trap() /* STUB: not implemented */; }

	/// Called when we're about to destroy a socket
	void AboutToDestroySocket( const CRawUDPSocketImpl *pSock )
	{ __builtin_trap() /* STUB: not implemented */; }

	// Queue a packet near the front of the queue.  It will go AFTER any packets
	// that have the same queue time
	void QueueNearFront( CLaggedPacket *pkt )
	{ __builtin_trap() /* STUB: not implemented */; }

	CLaggedPacket *m_pFirst = nullptr;
	CLaggedPacket *m_pLast = nullptr;

protected:

	/// Do whatever we're supposed to do with the next packet
	virtual void ProcessPacket( const CLaggedPacket &pkt ) = 0;
};

void CLaggedPacket::RemoveFromPacketLaggerList()
{ __builtin_trap() /* STUB: not implemented */; }

class CPacketLaggerSend final : public CPacketLagger
{
public:
	virtual void ProcessPacket( const CLaggedPacket &pkt ) override
	{ __builtin_trap() /* STUB: not implemented */; }
};

class CPacketLaggerRecv final : public CPacketLagger
{
public:
	virtual void ProcessPacket( const CLaggedPacket &pkt ) override
	{ __builtin_trap() /* STUB: not implemented */; }
};

static CPacketLaggerSend s_packetLagQueueSend;
static CPacketLaggerRecv s_packetLagQueueRecv;

EHandleOutOfOrder HandleOutOfOrderPacket( uint16 nWireSeqNum, LinkStatsTrackerBase &flowStats, const RecvPktInfo_t &ctx )
{ __builtin_trap() /* STUB: not implemented */; }

/// Object used to wake our background thread efficiently
#if defined( WAKE_THREAD_USING_EVENT )
	static ThreadWakeEvent s_hEventWakeThread = INVALID_THREAD_WAKE_EVENT;
#elif defined( WAKE_THREAD_USING_SOCKET_PAIR )
	static SOCKET s_hSockWakeThreadRead = INVALID_SOCKET;
	static SOCKET s_hSockWakeThreadWrite = INVALID_SOCKET;
#endif

// POSIX polling using poll().  (Or something that has extremely similar semantics that we can
// make work with a bit of compatibility glue.)  This list will be recreated any time a socket
// is created or destroyed
#ifdef USE_POLL
static CUtlVector<pollfd> s_vecPollFDs;
static bool s_bRecreatePollList = true;

#ifndef POLLEVENT_INVALID
	#define POLLEVENT_INVALID (-1)
#endif

#endif

#ifdef USE_EPOLL
static EPollHandle s_epollfd = INVALID_EPOLL_HANDLE;

static bool AddFDToEPoll( int fd, CRawUDPSocketImpl *pSock, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }
#endif

static std::thread *s_pServiceThread = nullptr;
static void (*s_fnServiceThreadInitCallback)() = nullptr;

bool IsServiceThreadRunning()
{ __builtin_trap() /* STUB: not implemented */; }

void WakeServiceThread()
{ __builtin_trap() /* STUB: not implemented */; }

inline SteamNetworkingMicroseconds RandomJitter( const GlobalConfigValue<float> &ValAvg, const GlobalConfigValue<float> &ValMax, const GlobalConfigValue<float> &ValPct )
{ __builtin_trap() /* STUB: not implemented */; }

bool CRawUDPSocketImpl::BSendRawPacketGather( int nChunks, const iovec *pChunks, const netadr_t &adrTo, int ecn ) const
{ __builtin_trap() /* STUB: not implemented */; }

void CRawUDPSocketImpl::InternalAddToCleanupQueue()
{ __builtin_trap() /* STUB: not implemented */; }

void CRawUDPSocketImpl::Close()
{ __builtin_trap() /* STUB: not implemented */; }

static SOCKET OpenUDPSocketBoundToSockAddr( const void *pSockaddr, size_t len, SteamNetworkingErrMsg &errMsg, int *pnIPv6AddressFamilies, int nBindInterface = -1 )
{ __builtin_trap() /* STUB: not implemented */; }

static CRawUDPSocketImpl *OpenRawUDPSocketInternal( CRecvPacketCallback callback, SteamNetworkingErrMsg &errMsg, const SteamNetworkingIPAddr *pAddrLocal, int *pnAddressFamilies, int nBindInterface = -1 )
{ __builtin_trap() /* STUB: not implemented */; }

#if STEAMNETWORKINGSOCKETS_ENABLE_MOCK

#include <algorithm>
#include <memory>

/////////////////////////////////////////////////////////////////////////////
//
// Mock network
//
/////////////////////////////////////////////////////////////////////////////

// Config supplied by TEST_mocknetwork_init(); valid when TEST_mocknetwork_active == true
static TEST_mocknetwork_config_t s_mockNetworkConfig;

// Third octet identifies the network in 127.0.X.Y addressing.
// Third octet = 100 means public/gateway network (127.0.100.x)
const uint32 k_nMockPublicIPv4Net = (100 << 8);

// IPv6 mock addresses use fd7f:0:X::Y.  Groups [4:6] (bytes 4-5) identify the network,
// mirroring the IPv4 third-octet scheme.  0x0100 ("100" in hex) = public network.
const uint16 k_nMockPublicIPv6NetID = 0x0100;

// Returns the network ID from bytes [4:6] of a mock IPv6 address (fd7f:0:X::Y),
// or 0 if the address is not in the mock IPv6 range.
static inline uint16 GetMockIPv6NetID( const uint8 *b )
{ __builtin_trap() /* STUB: not implemented */; }

// Custom implementation of IRawUDPSocket that applies the appropriate routing
// rules from the mocked network environment
class CUDPSocketMock : public IRawUDPSocket
{
public:

	bool BindLocal( CRecvPacketCallback userCallback, SteamNetworkingErrMsg &errMsg, const SteamNetworkingIPAddr &addrLocal )
	{ __builtin_trap() /* STUB: not implemented */; }

	virtual void SetCallbackRecvPacket( CRecvPacketCallback callback ) override
	{ __builtin_trap() /* STUB: not implemented */; }

	// Implements IRawUDPSocket
	virtual bool BSendRawPacketGather( int nChunks, const iovec *pChunks, const netadr_t &adrTo, int ecn = -1 ) const override final
	{ __builtin_trap() /* STUB: not implemented */; }

	virtual void Close() override
	{ __builtin_trap() /* STUB: not implemented */; }

protected:

	TEST_mocknetwork_interface_t m_ifaceConfig;
	const TEST_mocknetwork_gateway_t *m_pGatewayConfig; // null for public interfaces (no NAT)

	CUDPSocketMock( const TEST_mocknetwork_interface_t &ifaceConfig, const TEST_mocknetwork_gateway_t *pGatewayConfig )
		: m_ifaceConfig( ifaceConfig ), m_pGatewayConfig( pGatewayConfig ) { __builtin_trap() /* STUB: not implemented */; }

	// Total one-way latency for packets going to the public internet via this interface.
	// Sums interface send latency + gateway internal latency (VPN tunnel) + gateway external latency (WAN).
	int GetPublicSendLatencyMS() const
	{ __builtin_trap() /* STUB: not implemented */; }

	// The internal (LAN-side) socket
	CRawUDPSocketImpl *m_pSockLocal = nullptr;

	// The user-provided callback, kept separately so we can wrap it
	CRecvPacketCallback m_userCallback;

	// Derived classes override this to apply NAT rules
	virtual bool BCreateNATAndSend( int nChunks, const iovec *pChunks, const netadr_t &adrTo, int ecn ) = 0;

	// Forward a packet received on an external (public) port to the user callback.
	// Fixes up info.m_pSock to point to this mock socket so replies route correctly.
	void DispatchExternalPacket( const RecvPktInfo_t &info )
	{ __builtin_trap() /* STUB: not implemented */; }

	// Allocate a port on this interface's gateway public IP for a NAT entry
	CRawUDPSocketImpl *CreateExternalSock( CRecvPacketCallback callback )
	{ __builtin_trap() /* STUB: not implemented */; }

	// Send a packet, optionally delaying delivery by nDelayMS milliseconds.
	// NAT bookkeeping must be completed before calling this; only the wire send is delayed.
	bool SendDelayed( CRawUDPSocketImpl *pSock, int nChunks, const iovec *pChunks, const netadr_t &adrTo, int ecn, int nDelayMS ) const
	{ __builtin_trap() /* STUB: not implemented */; }

private:
	static void StaticRecvInternalPacketThunk( const RecvPktInfo_t &info, CUDPSocketMock *pSelf )
	{ __builtin_trap() /* STUB: not implemented */; }
};

// Public interface -- local IP is already on the public network, no NAT
class CUDPSocketMock_Public final : public CUDPSocketMock
{
public:
	CUDPSocketMock_Public( const TEST_mocknetwork_interface_t &iface )
		: CUDPSocketMock( iface, nullptr ) { __builtin_trap() /* STUB: not implemented */; }

	virtual bool BCreateNATAndSend( int nChunks, const iovec *pChunks, const netadr_t &adrTo, int ecn ) override
	{ __builtin_trap() /* STUB: not implemented */; }
};

// FullCone, RestrictedCone, and PortRestrictedCone all map one internal port to one external
// port.  They differ only in which inbound packets are allowed.
class CUDPSocketMock_OnePublicPort final : public CUDPSocketMock
{
public:
	CUDPSocketMock_OnePublicPort( const TEST_mocknetwork_interface_t &iface, const TEST_mocknetwork_gateway_t &gw )
		: CUDPSocketMock( iface, &gw )
	{ __builtin_trap() /* STUB: not implemented */; }

	virtual void Close() override
	{ __builtin_trap() /* STUB: not implemented */; }

private:

	CRawUDPSocketImpl *m_pSockExternal = nullptr;
	std::vector<netadr_t> m_vecAdrsSentTo;

	static void StaticRecvPacketThunk( const RecvPktInfo_t &info, CUDPSocketMock_OnePublicPort *self )
	{ __builtin_trap() /* STUB: not implemented */; }

	virtual bool BCreateNATAndSend( int nChunks, const iovec *pChunks, const netadr_t &adrTo, int ecn ) override
	{ __builtin_trap() /* STUB: not implemented */; }

	void RecvPacketExternal( const RecvPktInfo_t &info )
	{ __builtin_trap() /* STUB: not implemented */; }
};

// Symmetric NAT: every unique remote destination gets a separate external port
class CUDPSocketMock_Symmetric final : public CUDPSocketMock
{
public:
	CUDPSocketMock_Symmetric( const TEST_mocknetwork_interface_t &iface, const TEST_mocknetwork_gateway_t &gw )
		: CUDPSocketMock( iface, &gw ) { __builtin_trap() /* STUB: not implemented */; }

	virtual void Close() override
	{ __builtin_trap() /* STUB: not implemented */; }

private:

	struct NATEntry_t
	{
		CUDPSocketMock_Symmetric *m_pOwner = nullptr;
		netadr_t m_adrRemote;
		CRawUDPSocketImpl *m_pSockExternal = nullptr;
		~NATEntry_t()
		{ __builtin_trap() /* STUB: not implemented */; }
	};
	std::vector<std::unique_ptr<NATEntry_t>> m_vecNATEntries;

	static void StaticRecvPacketThunk( const RecvPktInfo_t &info, NATEntry_t *pEntry )
	{ __builtin_trap() /* STUB: not implemented */; }

	virtual bool BCreateNATAndSend( int nChunks, const iovec *pChunks, const netadr_t &adrTo, int ecn ) override
	{ __builtin_trap() /* STUB: not implemented */; }
};

#endif // STEAMNETWORKINGSOCKETS_ENABLE_MOCK


IRawUDPSocket *OpenRawUDPSocket( CRecvPacketCallback callback, SteamNetworkingErrMsg &errMsg, SteamNetworkingIPAddr *pAddrLocal, int *pnAddressFamilies )
{ __builtin_trap() /* STUB: not implemented */; }

/// Draw one specific UDP socket.  Returns false if we detect a
/// global shutdown attempt and abort
static bool DrainSocket( CRawUDPSocketImpl *pSock )
{ __builtin_trap() /* STUB: not implemented */; }

/// Poll all of our sockets, and dispatch the packets received.
/// This will return true if we own the lock, or false if we detected
/// a shutdown request and bailed without re-squiring the lock.
static bool PollRawUDPSockets( int nMaxTimeoutMS, bool bManualPoll )
{ __builtin_trap() /* STUB: not implemented */; }

void ProcessPendingDestroyClosedRawUDPSockets()
{ __builtin_trap() /* STUB: not implemented */; }

static void ProcessDeferredOperations()
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// Dual Wifi band support
//
/////////////////////////////////////////////////////////////////////////////

#ifdef STEAMNETWORKINGSOCKETS_ENABLE_DUALWIFI

#include <wlanapi.h>
static int s_ifaceDualWifiSecondary = -1; // -1 means we haven't tried yet.  Any other negative value means, we tried and failed
static HANDLE wlanHandle = INVALID_HANDLE_VALUE;

static HMODULE hModuleWlanAPI = NULL;

static
DWORD
(WINAPI *pWlanOpenHandle)(
    DWORD dwClientVersion,
    PVOID pReserved,
    PDWORD pdwNegotiatedVersion,
    PHANDLE phClientHandle
);

static
DWORD
(WINAPI *pWlanCloseHandle)(
    HANDLE hClientHandle,
    PVOID pReserved
);

static
DWORD
(WINAPI *pWlanEnumInterfaces)(
    HANDLE hClientHandle,
    PVOID pReserved,
    PWLAN_INTERFACE_INFO_LIST *ppInterfaceList
);

static
DWORD
( WINAPI *pWlanSetInterface)(
    HANDLE hClientHandle,
    CONST GUID *pInterfaceGuid,
    WLAN_INTF_OPCODE OpCode,
    DWORD dwDataSize,
    CONST PVOID pData,
    PVOID pReserved
);

static
DWORD
( WINAPI *pWlanQueryInterface)(
    HANDLE hClientHandle,
    CONST GUID *pInterfaceGuid,
    WLAN_INTF_OPCODE OpCode,
    PVOID pReserved,
    PDWORD pdwDataSize,
    PVOID *ppData,
    PWLAN_OPCODE_VALUE_TYPE pWlanOpcodeValueType
);



void DualWifiShutdown()
{
	if ( wlanHandle != INVALID_HANDLE_VALUE )
	{
		(*pWlanCloseHandle)( wlanHandle, nullptr );
		wlanHandle = INVALID_HANDLE_VALUE;
	}
	s_ifaceDualWifiSecondary = -1;
}

#if WDK_NTDDI_VERSION < 0x0A00000B	// These definitions are available in wlanapi.h in Windows SDK 10.0.22000.0
// !KLUDGE! Pasted from an early version of wlan.h.
namespace wlan_new
{
#ifdef __midl
// use the 4-byte enum
typedef [v1_enum] enum _WLAN_INTF_OPCODE {
#else
typedef enum _WLAN_INTF_OPCODE {
#endif
    wlan_intf_opcode_autoconf_start = 0x000000000,
    wlan_intf_opcode_autoconf_enabled,
    wlan_intf_opcode_background_scan_enabled,
    wlan_intf_opcode_media_streaming_mode,
    wlan_intf_opcode_radio_state,
    wlan_intf_opcode_bss_type,
    wlan_intf_opcode_interface_state,
    wlan_intf_opcode_current_connection,
    wlan_intf_opcode_channel_number,
    wlan_intf_opcode_supported_infrastructure_auth_cipher_pairs,
    wlan_intf_opcode_supported_adhoc_auth_cipher_pairs,
    wlan_intf_opcode_supported_country_or_region_string_list,
    wlan_intf_opcode_current_operation_mode,
    wlan_intf_opcode_supported_safe_mode,
    wlan_intf_opcode_certified_safe_mode,
    wlan_intf_opcode_hosted_network_capable,
    wlan_intf_opcode_management_frame_protection_capable,
    wlan_intf_opcode_secondary_sta_interfaces,
    wlan_intf_opcode_secondary_sta_synchronized_connections,
    wlan_intf_opcode_autoconf_end = 0x0fffffff,
    wlan_intf_opcode_msm_start = 0x10000100,
    wlan_intf_opcode_statistics,
    wlan_intf_opcode_rssi,
    wlan_intf_opcode_msm_end = 0x1fffffff,
    wlan_intf_opcode_security_start = 0x20010000,
    wlan_intf_opcode_security_end = 0x2fffffff,
    wlan_intf_opcode_ihv_start = 0x30000000,
    wlan_intf_opcode_ihv_end = 0x3fffffff
} WLAN_INTF_OPCODE, *PWLAN_INTF_OPCODE;
}
const WLAN_INTF_OPCODE wlan_intf_opcode_secondary_sta_synchronized_connections = (WLAN_INTF_OPCODE)wlan_new::wlan_intf_opcode_secondary_sta_synchronized_connections;
const WLAN_INTF_OPCODE wlan_intf_opcode_secondary_sta_interfaces = (WLAN_INTF_OPCODE)wlan_new::wlan_intf_opcode_secondary_sta_interfaces;
#endif // WDK_NTDDI_VERSION < 0x0A00000B

static void DualWifiInitFailed( const char *fmt, ... )
{ __builtin_trap() /* STUB: not implemented */; }

static int ConvertInterfaceGuidToIndex(const GUID& interfaceGuid)
{ __builtin_trap() /* STUB: not implemented */; }

class RenderGUID
{
	char buf[64];
public:
	RenderGUID( const GUID &guid )
	{ __builtin_trap() /* STUB: not implemented */; }
	const char *c_str() const { __builtin_trap() /* STUB: not implemented */; }
};

template <typename F>
bool MyGetProcAddress( F& fn, HMODULE hm, const char *pszName )
{ __builtin_trap() /* STUB: not implemented */; }

static int GetDualWifiSecondaryInterfaceIndex( int nSimulateMode )
{ __builtin_trap() /* STUB: not implemented */; }

IRawUDPSocket *CRawUDPSocketImpl::GetDualWifiSecondarySocket( int nEnableSetting )
{ __builtin_trap() /* STUB: not implemented */; }

#else

void DualWifiShutdown() { __builtin_trap() /* STUB: not implemented */; }

#endif

/////////////////////////////////////////////////////////////////////////////
//
// Service thread
//
/////////////////////////////////////////////////////////////////////////////

//
// Polling function.
// On entry: lock is held *exactly once*
// Returns: true - we want to keep running, lock is held
// Returns: false - stop request detected, lock no longer held
//
static bool SteamNetworkingSockets_InternalPoll( int msWait, bool bManualPoll )
{ __builtin_trap() /* STUB: not implemented */; }

static void SteamNetworkingThreadProc()
{ __builtin_trap() /* STUB: not implemented */; }

static void StopServiceThread()
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// Bound sockets / socket sharing
//
/////////////////////////////////////////////////////////////////////////////

class CDedicatedBoundSocket : public IBoundUDPSocket
{
private:
	inline virtual ~CDedicatedBoundSocket() { __builtin_trap() /* STUB: not implemented */; }
public:
	CDedicatedBoundSocket( IRawUDPSocket *pRawSock, const netadr_t &adr )
	: IBoundUDPSocket( pRawSock, adr ) { __builtin_trap() /* STUB: not implemented */; }

	CRecvPacketCallback m_callback;

	virtual void Close() OVERRIDE
	{ __builtin_trap() /* STUB: not implemented */; }
};

static void DedicatedBoundSocketCallback( const RecvPktInfo_t &info, CDedicatedBoundSocket *pSock )
{ __builtin_trap() /* STUB: not implemented */; }

IBoundUDPSocket *OpenUDPSocketBoundToHost( const netadr_t &adrRemote, CRecvPacketCallback callback, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

bool CreateBoundSocketPair( CRecvPacketCallback callback1, CRecvPacketCallback callback2, IBoundUDPSocket **ppOutSockets, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

CSharedSocket::CSharedSocket()
{ __builtin_trap() /* STUB: not implemented */; }

CSharedSocket::~CSharedSocket()
{ __builtin_trap() /* STUB: not implemented */; }

void CSharedSocket::DefaultCallbackRecvPacket( const RecvPktInfo_t &info, CSharedSocket *pSock )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSharedSocket::BInit( const SteamNetworkingIPAddr &localAddr, CRecvPacketCallback callbackUnknownAddress, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

void CSharedSocket::SetCallbackRecvPacket( CRecvPacketCallback callback )
{ __builtin_trap() /* STUB: not implemented */; }

void CSharedSocket::Kill()
{ __builtin_trap() /* STUB: not implemented */; }

void CSharedSocket::CloseRemoteHostByIndex( int idx )
{ __builtin_trap() /* STUB: not implemented */; }

IBoundUDPSocket *CSharedSocket::AddRemoteHost( const netadr_t &adrRemote, CRecvPacketCallback callback )
{ __builtin_trap() /* STUB: not implemented */; }

void CSharedSocket::RemoteHost::Close()
{ __builtin_trap() /* STUB: not implemented */; }

bool BSteamNetworkingSocketsLowLevelAddRef( SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

void SteamNetworkingSocketsLowLevelDecRef()
{ __builtin_trap() /* STUB: not implemented */; }

#ifdef DBGFLAG_VALIDATE
void SteamNetworkingSocketsLowLevelValidate( CValidator &validator )
{ __builtin_trap() /* STUB: not implemented */; }
#endif

bool ResolveHostname( const char* pszHostname, CUtlVector< SteamNetworkingIPAddr > *pAddrs )
{ __builtin_trap() /* STUB: not implemented */; }

inline bool GetLocalAddresses_IsReserved( const SteamNetworkingIPAddr &ipAddr )
{ __builtin_trap() /* STUB: not implemented */; }

// Convert an IPv4 netmask (host byte order) to a prefix length.
// Returns 0 if the mask is zero, non-contiguous, or otherwise bogus.
static int IPv4MaskToPrefixLen( uint32 mask )
{ __builtin_trap() /* STUB: not implemented */; }

// Convert a 16-byte IPv6 netmask to a prefix length.
// Returns 0 if the mask is zero, non-contiguous, or otherwise bogus.
static int IPv6MaskToPrefixLen( const uint8 *pMask )
{ __builtin_trap() /* STUB: not implemented */; }

bool GetLocalAddresses( CUtlVector<LocalAddress_t> *pAddrs )
{ __builtin_trap() /* STUB: not implemented */; }


} // namespace SteamNetworkingSocketsLib

using namespace SteamNetworkingSocketsLib;

STEAMNETWORKINGSOCKETS_INTERFACE void SteamNetworkingSockets_SetManualPollMode( bool bFlag )
{ __builtin_trap() /* STUB: not implemented */; }

STEAMNETWORKINGSOCKETS_INTERFACE void SteamNetworkingSockets_Poll( int msMaxWaitTime )
{ __builtin_trap() /* STUB: not implemented */; }

STEAMNETWORKINGSOCKETS_INTERFACE void SteamNetworkingSockets_SetServiceThreadInitCallback( void (*callback)() )
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// Mock network -- public API
//
/////////////////////////////////////////////////////////////////////////////

#if STEAMNETWORKINGSOCKETS_ENABLE_MOCK

bool TEST_mocknetwork_active = false;

void TEST_mocknetwork_init( const TEST_mocknetwork_config_t &config )
{ __builtin_trap() /* STUB: not implemented */; }

#endif // STEAMNETWORKINGSOCKETS_ENABLE_MOCK
