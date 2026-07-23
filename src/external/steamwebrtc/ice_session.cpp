//===================== Copyright (c) Valve Corporation. All Rights Reserved. ======================
#include "ice_session.h"
#include "steamwebrtc_internal.h"

#include <mutex>
#include <string.h>

#include <string>

#include <absl/types/optional.h>
#include <absl/memory/memory.h>
#include <api/async_resolver_factory.h>
#include <api/turn_customizer.h>
#include <rtc_base/network_route.h>
#include <rtc_base/bind.h>
#include <rtc_base/physical_socket_server.h>
#include <rtc_base/ssl_adapter.h>

#include <api/jsep.h>
#include <p2p/base/p2p_transport_channel.h>
#include <p2p/base/basic_packet_socket_factory.h>
#include <p2p/client/basic_port_allocator.h>

#include <pc/webrtc_sdp.h>

#ifdef _WIN32
	#define WIN32_LEAN_AND_MEAN
	#include <windows.h>
#else
	#include <pthread.h>
#endif

#ifdef _MSC_VER
#define strcasecmp _stricmp
#define strncasecmp _strnicmp
#endif

#ifndef Assert
	#if defined( STEAMWEBRTC_USE_STATIC_LIBS ) && defined( STEAMNETWORKINGSOCKETS_ENABLE_WEBRTC )
		#include <tier0/dbg.h>
	#else
		#define Assert(x) ((void)0)
	#endif
#endif

extern "C"
{
	static void (*g_fnWriteEvent_setsockopt)( int slevel, int sopt, int value ) = nullptr;
	static void (*g_fnWriteEvent_send)( int length ) = nullptr;
	static void (*g_fnWriteEvent_sendto)( void *addr, int length ) = nullptr;
}

extern "C"
{
STEAMWEBRTC_DECLSPEC IICESession *CreateWebRTCICESession( const ICESessionConfig &cfg, IICESessionDelegate *pDelegate, int nInterfaceVersion );
}

//-----------------------------------------------------------------------------
// Class to represent an ICE connection
//-----------------------------------------------------------------------------
class CICESession final : public IICESession, public sigslot::has_slots<>, private rtc::MessageHandler
{
public:
	CICESession( IICESessionDelegate *pDelegate );
	virtual ~CICESession();

	bool BInitialize( const ICESessionConfig &cfg );
	bool BInitializeOnSocketThread( const ICESessionConfig &cfg );
	void DestroyOnSocketThread();
	bool BShuttingDown() const { __builtin_trap() /* STUB: not implemented */; }
	static bool IsOnSocketThread() { __builtin_trap() /* STUB: not implemented */; }

	//
	// IICESession
	//
	virtual void Destroy() override;
	virtual bool BSendData( const void *pData, size_t nSize ) override;
	virtual void SetRemoteAuth( const char *pszUserFrag, const char *pszPwdFrag ) override;
	virtual EICECandidateType AddRemoteIceCandidate( const char *pszCandidate ) override;
	virtual bool GetWritableState() override;
	virtual int GetPing() override;
	virtual bool GetRoute( EICECandidateType &eLocalCandidate, EICECandidateType &eRemoteCandidate, CandidateAddressString &szRemoteAddress ) override;
	virtual void SetWriteEvent_setsockopt( void (*fn)( int slevel, int sopt, int value ) ) override { __builtin_trap() /* STUB: not implemented */; }
	virtual void SetWriteEvent_send( void (*fn)( int length ) ) override { __builtin_trap() /* STUB: not implemented */; }
	virtual void SetWriteEvent_sendto( void (*fn)( void *addr, int length ) ) override { __builtin_trap() /* STUB: not implemented */; }

	// rtc::MessageHandler
	virtual void OnMessage( rtc::Message* msg ) override;


private:
	static std::mutex s_mutex;
	static int s_nInstaneCount;
	static rtc::Thread *s_pSocketThread;
	static rtc::PhysicalSocketServer *s_pSocketServer;

	int m_nAllowedCandidateTypes;

	bool m_bShuttingDown = false;
	IICESessionDelegate *m_pDelegate = nullptr;
	bool writable_ = false;
	std::unique_ptr<cricket::P2PTransportChannel> ice_transport_;
	std::unique_ptr<rtc::BasicNetworkManager> default_network_manager_;
	std::unique_ptr<rtc::BasicPacketSocketFactory> default_socket_factory_;
	std::unique_ptr< cricket::BasicPortAllocator > port_allocator_;

	void CacheRouteAndPing();
	int m_nCachedPing = -1;
	bool m_bCachedRouteValid = false;
	EICECandidateType m_eCachedRouteLocalCandidate;
	EICECandidateType m_eCachedRouteRemoteCandidate;
	CandidateAddressString m_szCachedRouteRemoteAddress;
	std::mutex m_mutexCachedRoute;

	// ICE signals
	void OnTransportGatheringState_n(cricket::IceTransportInternal* transport);
	void OnTransportCandidateGathered_n(cricket::IceTransportInternal* transport, const cricket::Candidate& candidate);
	void OnTransportCandidatesRemoved_n(cricket::IceTransportInternal* transport, const cricket::Candidates& candidates);
	void OnTransportRoleConflict_n(cricket::IceTransportInternal* transport);
	void OnTransportStateChanged_n(cricket::IceTransportInternal* transport);
	void OnWritableState(rtc::PacketTransportInternal* transport);
	void OnReadPacket(
		rtc::PacketTransportInternal* transport,
		const char* data,
		size_t size,
		const int64_t& packet_time,
		int flags);
	void OnSentPacket(rtc::PacketTransportInternal* transport, const rtc::SentPacket& sent_packet);
	void OnReadyToSend(rtc::PacketTransportInternal* transport);
	void OnReceivingState(rtc::PacketTransportInternal* transport);
	void OnNetworkRouteChanged(absl::optional<rtc::NetworkRoute> network_route);
};


#define AssertOnSocketThread() Assert( CICESession::IsOnSocketThread() )
#define AssertNotOnSocketThread() Assert( !CICESession::IsOnSocketThread() )

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
IICESession *CreateWebRTCICESession( const ICESessionConfig &cfg, IICESessionDelegate *pDelegate, int nInterfaceVersion )
{ __builtin_trap() /* STUB: not implemented */; }

std::mutex CICESession::s_mutex;
int CICESession::s_nInstaneCount = 0;
rtc::Thread *CICESession::s_pSocketThread = nullptr;
rtc::PhysicalSocketServer *CICESession::s_pSocketServer = nullptr;

//-----------------------------------------------------------------------------
// Constructor
//-----------------------------------------------------------------------------
CICESession::CICESession( IICESessionDelegate *pDelegate ) :
	m_pDelegate( pDelegate )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Destructor
//-----------------------------------------------------------------------------
CICESession::~CICESession()
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
bool CICESession::BInitialize( const ICESessionConfig &cfg )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
bool CICESession::BInitializeOnSocketThread( const ICESessionConfig &cfg )
{ __builtin_trap() /* STUB: not implemented */; }

void CICESession::DestroyOnSocketThread()
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
void CICESession::Destroy()
{ __builtin_trap() /* STUB: not implemented */; }

static EICECandidateType GetICECandidateType( const cricket::Candidate &candidate )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
EICECandidateType CICESession::AddRemoteIceCandidate( const char *pszCandidate )
{ __builtin_trap() /* STUB: not implemented */; }

const uint32_t SEND_PACKET_IN_GOOGLE_THREAD = 1000;
struct SendPacktetInGoogleThread : rtc::MessageData
{
	size_t nSize;
	char data[4];
};

void CICESession::OnMessage( rtc::Message* msg )
{ __builtin_trap() /* STUB: not implemented */; }

bool CICESession::BSendData( const void *pData, size_t nSize )
{ __builtin_trap() /* STUB: not implemented */; }

void CICESession::SetRemoteAuth( const char *pszUserFrag, const char *pszPwd )
{ __builtin_trap() /* STUB: not implemented */; }

bool CICESession::GetWritableState()
{ __builtin_trap() /* STUB: not implemented */; }

int CICESession::GetPing()
{ __builtin_trap() /* STUB: not implemented */; }

void CICESession::CacheRouteAndPing()
{ __builtin_trap() /* STUB: not implemented */; }

bool CICESession::GetRoute( EICECandidateType &eLocalCandidate, EICECandidateType &eRemoteCandidate, CandidateAddressString &szRemoteAddress )
{ __builtin_trap() /* STUB: not implemented */; }

void CICESession::OnTransportGatheringState_n(cricket::IceTransportInternal* transport)
{ __builtin_trap() /* STUB: not implemented */; }

void CICESession::OnTransportCandidateGathered_n(cricket::IceTransportInternal* transport, const cricket::Candidate& candidate)
{ __builtin_trap() /* STUB: not implemented */; }

void CICESession::OnTransportCandidatesRemoved_n(cricket::IceTransportInternal* transport, const cricket::Candidates& candidates)
{ __builtin_trap() /* STUB: not implemented */; }

void CICESession::OnTransportRoleConflict_n(cricket::IceTransportInternal* transport)
{ __builtin_trap() /* STUB: not implemented */; }

void CICESession::OnTransportStateChanged_n(cricket::IceTransportInternal* transport)
{ __builtin_trap() /* STUB: not implemented */; }

void CICESession::OnWritableState(rtc::PacketTransportInternal* transport)
{ __builtin_trap() /* STUB: not implemented */; }

void CICESession::OnReadPacket(
	rtc::PacketTransportInternal* transport,
	const char* data,
	size_t size,
	const int64_t& packet_time,
	int flags
) { __builtin_trap() /* STUB: not implemented */; }

void CICESession::OnSentPacket(rtc::PacketTransportInternal* transport, const rtc::SentPacket& sent_packet)
{ __builtin_trap() /* STUB: not implemented */; }

void CICESession::OnReadyToSend(rtc::PacketTransportInternal* transport)
{ __builtin_trap() /* STUB: not implemented */; }

void CICESession::OnReceivingState(rtc::PacketTransportInternal* transport)
{ __builtin_trap() /* STUB: not implemented */; }

void CICESession::OnNetworkRouteChanged(absl::optional<rtc::NetworkRoute> network_route)
{ __builtin_trap() /* STUB: not implemented */; }
