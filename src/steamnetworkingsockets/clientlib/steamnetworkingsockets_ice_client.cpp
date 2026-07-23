//====== Copyright Valve Corporation, All rights reserved. ====================
//
// Implementation of (the most important subset of) the ICE protocol
//
// https://datatracker.ietf.org/doc/html/rfc8489

#include "steamnetworkingsockets_ice_client.h"
#ifdef STEAMNETWORKINGSOCKETS_ENABLE_ICE

#include "csteamnetworkingsockets.h"
#include <tier0/platform_sockets.h>
#include "crypto.h"
#include "steamnetworkingsockets_mock.h"

// Put everything in a namespace, so we don't violate the one definition rule
namespace SteamNetworkingSocketsLib {

namespace {

static uint32 CRC32( const unsigned char *buf, int len );

// Returns true if remoteAddr falls on the same LAN as localAddr/nPrefixLen.
// Requires the local address to be in private/reserved IP space; this prevents
// two hosts with public datacenter IPs on a shared subnet from being mistakenly
// classified as a fast LAN hop.
static bool IsRemoteAddressOnLocalSubnet( const netadr_t &localAddr, int nPrefixLen, const netadr_t &remoteAddr )
{ __builtin_trap() /* STUB: not implemented */; }



/* After the STUN header are zero or more attributes.  Each attribute
   MUST be TLV encoded, with a 16-bit type, 16-bit length, and value.
   Each STUN attribute MUST end on a 32-bit boundary.  As mentioned
   above, all fields in an attribute are transmitted most significant
   bit first.

      0                   1                   2                   3
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |         Type                  |            Length             |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                         Value (variable)                ....
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+ */
static const uint32* DecodeSTUNAttribute( const uint32 *pData, const uint32 *pDataEnd, STUNAttribute* pAttribute )
{ __builtin_trap() /* STUB: not implemented */; }

static uint32* WriteGenericSTUNAttribute( uint32 *pData, STUNAttribute* pAttribute )
{ __builtin_trap() /* STUB: not implemented */; }

static bool ReadMappedAddress( const STUNAttribute *pAttr, netadr_t* pAddr )
{ __builtin_trap() /* STUB: not implemented */; }


static uint32* WriteMappedAddress( uint32* pBuffer, const netadr_t& localAddr, const uint32* pTransactionID )
{ __builtin_trap() /* STUB: not implemented */; }

// Decode any XOR-encoded address attribute (XOR-MAPPED-ADDRESS, XOR-RELAYED-ADDRESS, etc.).
// Does NOT check the attribute type -- callers are responsible for passing the right attr.
static bool ReadXORAddressAttribute( const STUNAttribute *pAttr, const STUNHeader *pHeader, netadr_t* pAddr )
{ __builtin_trap() /* STUB: not implemented */; }

static bool ReadXORMappedAddress( const STUNAttribute *pAttr, const STUNHeader *pHeader, netadr_t* pAddr )
{ __builtin_trap() /* STUB: not implemented */; }

static uint32* WriteXORMappedAddress( uint32* pBuffer, const netadr_t& localAddr, const uint32* pTransactionID )
{ __builtin_trap() /* STUB: not implemented */; }

static bool ReadAnyMappedAddress( const STUNAttribute *pAttrs, uint32 nAttributes, const STUNHeader *pHeader, netadr_t* pAddr )
{ __builtin_trap() /* STUB: not implemented */; }

static const STUNAttribute* FindAttributeOfType( const STUNAttribute *pAttrs, uint32 nAttributes, const uint32 nType )
{ __builtin_trap() /* STUB: not implemented */; }


static uint32* ReserveFingerprintAttribute( uint32 *pBuffer )
{ __builtin_trap() /* STUB: not implemented */; }

static uint32* WriteFingerprintAttribute( uint32 *pBuffer, uint32 *pMessageStart )
{ __builtin_trap() /* STUB: not implemented */; }


static uint32* ReserveMessageIntegritySHA256Attribute( uint32 *pBuffer )
{ __builtin_trap() /* STUB: not implemented */; }

static uint32* WriteMessageIntegritySHA256Attribute( uint32 *pBuffer, uint32 *pMessageStart, const uint8 *pubKey, uint32 cubKey )
{ __builtin_trap() /* STUB: not implemented */; }


static uint32* ReserveMessageIntegrityAttribute( uint32 *pBuffer )
{ __builtin_trap() /* STUB: not implemented */; }

static uint32* WriteMessageIntegrityAttribute( uint32 *pBuffer, uint32 *pMessageStart, const uint8 *pubKey, uint32 cubKey )
{ __builtin_trap() /* STUB: not implemented */; }

// Parse STUN attributes and verify message integrity/fingerprint.
// pubKey/cubKey may be null/0 to skip integrity verification.
static bool ParseSTUNAttributes( const RecvPktInfo_t &info, const uint8 *pubKey, uint32 cubKey, CUtlVector< STUNAttribute >* pVecAttrs )
{ __builtin_trap() /* STUB: not implemented */; }

static uint32 EncodeSTUNPacket( uint32* messageBuffer, uint16 nMessageType, int nEncoding, uint32* pTransactionID, const netadr_t& toAddr, const uint8 *pubKey, uint32 cubKey, STUNAttribute* pAttrs, int nAttrs  )
{ __builtin_trap() /* STUB: not implemented */; }



/* Reference implementation of CRC32, adapted from
    https://datatracker.ietf.org/doc/html/rfc1952#section-8
*/

 /* Table of CRCs of all 8-bit messages. */
uint32 crc_table[256];

/* Flag: has the table been computed? Initially false. */
int crc_table_computed = 0;

/* Make the table for a fast CRC. */
void make_crc_table(void)
{ __builtin_trap() /* STUB: not implemented */; }

/*   Update a running crc with the bytes buf[0..len-1] and return
the updated crc. The crc should be initialized to zero. Pre- and
post-conditioning (one's complement) is performed within this
function so it shouldn't be done by the caller. Usage example:

    unsigned long crc = 0L;

    while (read_buffer(buffer, length) != EOF) {
    crc = update_crc(crc, buffer, length);
    }
    if (crc != original_crc) error();
*/
uint32 update_crc( uint32 crc, const unsigned char *buf, int len)
{ __builtin_trap() /* STUB: not implemented */; }

/* Return the CRC of the bytes buf[0..len-1]. */
static uint32 CRC32( const unsigned char *buf, int len )
{
    return update_crc( 0L, buf, len );
}

// Parse a candidate-attribute from https://datatracker.ietf.org/doc/html/rfc5245#section-15.1
// Ex: candidate:2442523459 0 udp 2122262784 2602:801:f001:1034:5078:221c:76b:a3d6 63368 typ host generation 0 ufrag WLM82 network-id 2
bool ParseRFC5245CandidateAttribute( const char *pszAttr, RFC5245CandidateAttr *pAttr )
{ __builtin_trap() /* STUB: not implemented */; }

} // namespace <anonymous>

/////////////////////////////////////////////////////////////////////////////
//
// Test counters
//
// Simple per-connection counters for use by the test suite.  Incremented
// deep in the ICE stack; read and reset by test_p2p.cpp.  Not thread-safe
// (ICE runs under the global lock) and not compiled for shipping builds.
//
/////////////////////////////////////////////////////////////////////////////

int TEST_ICE_ctr_binding_req_send = 0;  // binding requests we sent (srflx gather + connectivity checks)
int TEST_ICE_ctr_binding_req_recv = 0;  // binding requests received from peer
int TEST_ICE_ctr_binding_resp_send = 0; // binding responses we sent
int TEST_ICE_ctr_binding_resp_recv = 0; // binding responses we received
int TEST_ICE_ctr_srflx_send       = 0;  // STUN binding requests sent for srflx discovery
int TEST_ICE_ctr_allocate_send    = 0;  // TURN allocate requests sent
int TEST_ICE_ctr_refresh_send     = 0;  // TURN refresh requests sent
int TEST_ICE_ctr_send_ind_send      = 0;  // TURN send indications sent (data out via relay)
int TEST_ICE_ctr_data_ind_recv      = 0;  // TURN data indications received (data in via relay)
int TEST_ICE_ctr_binding_req_retx        = 0;  // binding request retransmissions (not counting initial send)
int TEST_ICE_ctr_allocate_retx           = 0;  // TURN allocate request retransmissions
int TEST_ICE_ctr_refresh_retx            = 0;  // TURN refresh request retransmissions
int TEST_ICE_ctr_create_permission_retx  = 0;  // TURN CreatePermission request retransmissions

void TEST_ICE_ctr_Reset()
{ __builtin_trap() /* STUB: not implemented */; }

void TEST_ICE_ctr_Print()
{ __builtin_trap() /* STUB: not implemented */; }


/////////////////////////////////////////////////////////////////////////////
//
// CSteamNetworkingSocketsSTUNRequest
//
/////////////////////////////////////////////////////////////////////////////

CSteamNetworkingSocketsSTUNRequest::CSteamNetworkingSocketsSTUNRequest( ICESessionInterface *pInterface )
    : m_pInterface( pInterface )
    , m_addrRelay{}
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkingSocketsSTUNRequest::~CSteamNetworkingSocketsSTUNRequest()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingSocketsSTUNRequest::Queue( uint32 nMessageType, int nEncoding, netadr_t remoteAddr, RecvSTUNPacketCallback_t cb, STUNAttribute *pExtraAttrs, int nExtraAttrs )
{ __builtin_trap() /* STUB: not implemented */; }


void CSteamNetworkingSocketsSTUNRequest::RetriggerNow()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingSocketsSTUNRequest::Think( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingSocketsSTUNRequest::ReplyPacketReceived( const RecvPktInfo_t &info, const STUNHeader &header )
{ __builtin_trap() /* STUB: not implemented */; }


/////////////////////////////////////////////////////////////////////////////
//
// ICESessionInterface
//
/////////////////////////////////////////////////////////////////////////////

void ICESessionInterface::QueueBindRequest( const netadr_t &addrSTUNServer, RecvSTUNPacketCallback_t cb, int nEncoding )
{ __builtin_trap() /* STUB: not implemented */; }

bool ICESessionInterface::QueueTURNRequest( uint32 nMsgType, int nEncoding, const netadr_t &addrTURNServer, RecvSTUNPacketCallback_t cb, STUNAttribute *pExtraAttrs, int nExtraAttrs )
{ __builtin_trap() /* STUB: not implemented */; }

void ICESessionInterface::QueueAllocateRequest( const netadr_t &addrTURNServer, RecvSTUNPacketCallback_t cb, int nEncoding )
{ __builtin_trap() /* STUB: not implemented */; }

void ICESessionInterface::QueueRefreshRequest( RecvSTUNPacketCallback_t cb, int nEncoding )
{ __builtin_trap() /* STUB: not implemented */; }

// Send a gathered packet to the pair, routing via TURN Send Indication if the
// local candidate is a relay.  For non-relay pairs this is a thin wrapper around
// BSendRawPacketGather.
bool ICESessionInterface::SendPacketGather( int nChunks, const iovec *pChunks, int cbPayload, const netadr_t &addrPeer, const netadr_t &addrRelay )
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// CSteamNetworkingICESession
//
/////////////////////////////////////////////////////////////////////////////
CSteamNetworkingICESession::CSteamNetworkingICESession( EICERole role, CSteamNetworkingICESessionCallbacks *pCallbacks, int nEncoding )
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkingICESession::CSteamNetworkingICESession( const ICESessionConfig& cfg, CSteamNetworkingICESessionCallbacks *pCallbacks )
{ __builtin_trap() /* STUB: not implemented */; }


CSteamNetworkingICESession::~CSteamNetworkingICESession()
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkingICESession::SendPacketGather( int nChunks, const iovec *pChunks, int cbSendTotal )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::SetRemoteUsername( const char *pszUsername )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::SetRemotePassword( const char *pszPassword )
{ __builtin_trap() /* STUB: not implemented */; }

EICECandidateType CSteamNetworkingICESession::AddPeerCandidate( const RFC5245CandidateAttr& attr )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::InvalidateInterfaceList()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::SetSelectedCandidatePair( ICECandidatePair *pPair )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::InternalDeleteCandidatePair( ICECandidatePair *pPair )
{ __builtin_trap() /* STUB: not implemented */; }

int CSteamNetworkingICESession::GetPing() const
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::StartSession()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::GatherInterfaces()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::OnPacketReceived( const RecvPktInfo_t &info, ICESessionInterface *pInterface, netadr_t *pAddrRelay )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::StaticPacketReceived( const RecvPktInfo_t &info, ICESessionInterface *pContext )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::Think( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::Think_DiscoverServerReflexiveCandidates()
{ __builtin_trap() /* STUB: not implemented */; }



void CSteamNetworkingICESession::Think_DiscoverRelayCandidate()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::STUNRequestCallback_AllocateRelay( const RecvSTUNPktInfo_t &info )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::STUNRequestCallback_RefreshAllocation( const RecvSTUNPktInfo_t &info )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::Think_TURNMaintenance( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::STUNRequestCallback_CreatePermission( const RecvSTUNPktInfo_t &info )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::STUNRequestCallback_ServerReflexiveCandidate( const RecvSTUNPktInfo_t &info )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::STUNRequestCallback_ServerReflexiveKeepAlive( const RecvSTUNPktInfo_t &info )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::UpdateKeepalive( ICESessionInterface *pIntf )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::Think_KeepAliveOnCandidates( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::Think_TestPeerConnectivity()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingICESession::STUNRequestCallback_PeerConnectivityCheck( const RecvSTUNPktInfo_t &info )
{ __builtin_trap() /* STUB: not implemented */; }


/////////////////////////////////////////////////////////////////////////////
//
// ICESessionInterface / CSteamNetworkingICESession::ICECandidateBase
//
/////////////////////////////////////////////////////////////////////////////

CSteamNetworkingICESession::ICECandidateBase::ICECandidateBase()
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkingICESession::ICECandidateBase::ICECandidateBase( ICECandidateKind t, const netadr_t& addr )
{ __builtin_trap() /* STUB: not implemented */; }

// Compute the RFC 5245 candidate-attribute string, determine the family-specific
// EICECandidateType, and dispatch OnLocalCandidateDiscovered to the session callbacks.
// Ex: candidate:2442523459 0 udp 2122262784 2602:801:f001:1034:5078:221c:76b:a3d6 63368 typ host generation 0 ufrag WLM82 network-id 2
void ICESessionInterface::NotifyLocalCandidateDiscovered( ICECandidateKind kind, const netadr_t& addr )
{ __builtin_trap() /* STUB: not implemented */; }

EICECandidateType CalcICECandidateType( ICECandidateKind kind, const netadr_t& addr )
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// CSteamNetworkingICESession::ICECandidatePair
//
/////////////////////////////////////////////////////////////////////////////
CSteamNetworkingICESession::ICECandidatePair::ICECandidatePair( const ICELocalCandidate& localCandidate, const ICEPeerCandidate& remoteCandidate, EICERole role )
    : m_localCandidate( localCandidate ),
      m_remoteCandidate( remoteCandidate ),
      m_nState( kICECandidatePairState_Frozen ),
      m_bNominated( false )
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// CConnectionTransportP2PICE_Valve
//
/////////////////////////////////////////////////////////////////////////////
CConnectionTransportP2PICE_Valve::CConnectionTransportP2PICE_Valve( CSteamNetworkConnectionP2P &connection )
    : CConnectionTransportP2PICE( connection )
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_Valve::Init( const ICESessionConfig& cfg )
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_Valve::TransportFreeResources()
{ __builtin_trap() /* STUB: not implemented */; }

bool CConnectionTransportP2PICE_Valve::BCanSendEndToEndData() const
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_Valve::RecvRendezvous( const CMsgICERendezvous &msg, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

bool CConnectionTransportP2PICE_Valve::SendPacket( const void *pkt, int cbPkt )
{ __builtin_trap() /* STUB: not implemented */; }

bool CConnectionTransportP2PICE_Valve::SendPacketGather( int nChunks, const iovec *pChunks, int cbSendTotal )
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_Valve::OnLocalCandidateDiscovered( EICECandidateType type, const char *pszCandidateStr )
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_Valve::OnConnectionSelected( const ICELocalCandidate& localCandidate, const CSteamNetworkingICESession::ICECandidateBase& remoteCandidate )
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_Valve::OnPacketReceived( const RecvPktInfo_t &info )
{ __builtin_trap() /* STUB: not implemented */; }

} // namespace SteamNetworkingSocketsLib

#endif // #ifdef STEAMNETWORKINGSOCKETS_ENABLE_ICE
