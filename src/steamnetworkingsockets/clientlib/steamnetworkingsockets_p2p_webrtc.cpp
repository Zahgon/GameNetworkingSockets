//====== Copyright Valve Corporation, All rights reserved. ====================

#include "steamnetworkingsockets_p2p_webrtc.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

#ifdef STEAMNETWORKINGSOCKETS_ENABLE_WEBRTC

extern "C" {
CreateICESession_t g_SteamNetworkingSockets_CreateICESessionFunc = nullptr;
}

// Put everything in a namespace, so we don't violate the one definition rule
namespace SteamNetworkingSocketsLib {

/////////////////////////////////////////////////////////////////////////////
//
// CConnectionTransportP2PICE_WebRTC
//
/////////////////////////////////////////////////////////////////////////////

CConnectionTransportP2PICE_WebRTC::CConnectionTransportP2PICE_WebRTC( CSteamNetworkConnectionP2P &connection )
: CConnectionTransportP2PICE( connection )
, m_pICESession( nullptr )
, m_mutexPacketQueue( "ice_packet_queue", LockDebugInfo::k_nOrder_Max ) // never take another lock while holding this
{ __builtin_trap() /* STUB: not implemented */; }

CConnectionTransportP2PICE_WebRTC::~CConnectionTransportP2PICE_WebRTC()
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_WebRTC::TransportFreeResources()
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_WebRTC::Init( const ICESessionConfig &cfg )
{ __builtin_trap() /* STUB: not implemented */; }

bool CConnectionTransportP2PICE_WebRTC::SendPacket( const void *pkt, int cbPkt )
{ __builtin_trap() /* STUB: not implemented */; }

bool CConnectionTransportP2PICE_WebRTC::SendPacketGather( int nChunks, const iovec *pChunks, int cbSendTotal )
{ __builtin_trap() /* STUB: not implemented */; }

bool CConnectionTransportP2PICE_WebRTC::BCanSendEndToEndData() const
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_WebRTC::UpdateRoute()
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_WebRTC::RouteOrWritableStateChanged()
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_WebRTC::RecvRendezvous( const CMsgICERendezvous &msg, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_WebRTC::P2PTransportThink( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// IICESessionDelegate handlers
//
// NOTE: These can be invoked from any thread,
// and we won't hold the lock
//
/////////////////////////////////////////////////////////////////////////////

/// A glue object used to take a callback from ICE, which might happen in
/// any thread, and execute it with the proper locks.
class IConnectionTransportP2PICERunWithLock : private CQueuedTaskOnTarget<CConnectionTransportP2PICE_WebRTC>
{
public:

	/// Execute the callback.  The global lock and connection locks will be held.
	virtual void RunTransportP2PICE( CConnectionTransportP2PICE_WebRTC *pTransport ) = 0;

	inline void Queue( CConnectionTransportP2PICE_WebRTC *pTransport, const char *pszTag )
	{ __builtin_trap() /* STUB: not implemented */; }

	inline void RunOrQueue( CConnectionTransportP2PICE_WebRTC *pTransport, const char *pszTag )
	{ __builtin_trap() /* STUB: not implemented */; }

private:
	inline bool Setup( CConnectionTransportP2PICE_WebRTC *pTransport )
	{ __builtin_trap() /* STUB: not implemented */; }

	virtual void Run()
	{ __builtin_trap() /* STUB: not implemented */; }
};


void CConnectionTransportP2PICE_WebRTC::Log( IICESessionDelegate::ELogPriority ePriority, const char *pszMessageFormat, ... )
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_WebRTC::OnLocalCandidateGathered( EICECandidateType eType, const char *pszCandidate )
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_WebRTC::DrainPacketQueue( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_WebRTC::OnWritableStateChanged()
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_WebRTC::OnRouteChanged()
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PICE_WebRTC::OnData( const void *pPkt, size_t nSize )
{ __builtin_trap() /* STUB: not implemented */; }

} // namespace SteamNetworkingSocketsLib

#endif // #ifdef STEAMNETWORKINGSOCKETS_ENABLE_WEBRTC
