//====== Copyright Valve Corporation, All rights reserved. ====================

#include "steamnetworkingsockets_p2p.h"
#include "csteamnetworkingsockets.h"
#include "../steamnetworkingsockets_certstore.h"
#include "crypto.h"

#ifdef STEAMNETWORKINGSOCKETS_ENABLE_SDR
	#include "sdr/steamnetworkingsockets_sdr_p2p.h"
	#include "sdr/steamnetworkingsockets_sdr_client.h"
	#ifdef SDR_ENABLE_HOSTED_SERVER
		#include "sdr/steamnetworkingsockets_sdr_hostedserver.h"
	#endif
#endif

#ifdef STEAMNETWORKINGSOCKETS_ENABLE_ICE
	#include "steamnetworkingsockets_p2p_ice.h"
#endif

#ifdef STEAMNETWORKINGSOCKETS_ENABLE_STEAMNETWORKINGMESSAGES
	#include "csteamnetworkingmessages.h"
#endif

#include "tier0/memdbgoff.h"

#ifdef STEAMNETWORKINGSOCKETS_ENABLE_DIAGNOSTICSUI
	#include "../../common/steammessages_gamenetworkingui.pb.h"
#endif

#ifdef STEAMNETWORKINGSOCKETS_ENABLE_FAKEIP
	#include <steam/steamnetworkingfakeip.h>
#endif

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

// Put everything in a namespace, so we don't violate the one definition rule
namespace SteamNetworkingSocketsLib {

// This table is protected by the global lock
CUtlHashMap<RemoteConnectionKey_t,CSteamNetworkConnectionP2P*, std::equal_to<RemoteConnectionKey_t>, RemoteConnectionKey_t::Hash > g_mapP2PConnectionsByRemoteInfo;

constexpr SteamNetworkingMicroseconds k_usecWaitForControllingAgentBeforeSelectingNonNominatedTransport = 1*k_nMillion;

// Retry timeout for reliable messages in P2P signals
constexpr SteamNetworkingMicroseconds k_usecP2PSignalReliableRTO = k_nMillion;

VirtualPortRender::VirtualPortRender( int nVirtualPort )
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// CSteamNetworkListenSocketP2P
//
/////////////////////////////////////////////////////////////////////////////

CSteamNetworkListenSocketP2P::CSteamNetworkListenSocketP2P( CSteamNetworkingSockets *pSteamNetworkingSocketsInterface )
: CSteamNetworkListenSocketBase( pSteamNetworkingSocketsInterface )
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkListenSocketP2P::~CSteamNetworkListenSocketP2P()
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkListenSocketP2P::BInit( int nLocalVirtualPort, int nOptions, const SteamNetworkingConfigValue_t *pOptions, SteamDatagramErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// CSteamNetworkConnectionP2P
//
/////////////////////////////////////////////////////////////////////////////

CSteamNetworkConnectionP2P::CSteamNetworkConnectionP2P( CSteamNetworkingSockets *pSteamNetworkingSocketsInterface, ConnectionScopeLock &scopeLock )
: CSteamNetworkConnectionBase( pSteamNetworkingSocketsInterface, scopeLock )
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkConnectionP2P::~CSteamNetworkConnectionP2P()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::GetConnectionTypeDescription_GetP2PType( ConnectionTypeDescription_t &szDescription ) const
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::GetConnectionTypeDescription( ConnectionTypeDescription_t &szDescription ) const
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionP2P::BInitConnect(
	ISteamNetworkingConnectionSignaling *pSignaling,
	const SteamNetworkingIdentity *pIdentityRemote, int nRemoteVirtualPort,
	int nOptions, const SteamNetworkingConfigValue_t *pOptions,
	CSteamNetworkConnectionP2P **pOutMatchingSymmetricConnection,
	SteamDatagramErrMsg &errMsg
)
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionP2P::BInitP2PConnectionCommon( SteamNetworkingMicroseconds usecNow, int nOptions, const SteamNetworkingConfigValue_t *pOptions, SteamDatagramErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::RemoveP2PConnectionMapByRemoteInfo()
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionP2P::BEnsureInP2PConnectionMapByRemoteInfo( SteamDatagramErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionP2P::BBeginAcceptFromSignal(
	const CMsgSteamNetworkingP2PRendezvous_ConnectRequest &msgConnectRequest,
	SteamDatagramErrMsg &errMsg,
	SteamNetworkingMicroseconds usecNow
) { __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::ChangeRoleToServerAndAccept( const CMsgSteamNetworkingP2PRendezvous &msg, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkConnectionP2P *CSteamNetworkConnectionP2P::AsSteamNetworkConnectionP2P()
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionP2P::BInitSDRTransport( SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::FreeResources()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::DestroyTransport()
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkConnectionP2P *CSteamNetworkConnectionP2P::FindDuplicateConnection( CSteamNetworkingSockets *pInterfaceLocal, int nLocalVirtualPort, const SteamNetworkingIdentity &identityRemote, int nRemoteVirtualPort, bool bOnlySymmetricConnections, CSteamNetworkConnectionP2P *pIgnore )
{ __builtin_trap() /* STUB: not implemented */; }

EResult CSteamNetworkConnectionP2P::AcceptConnection( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

EResult CSteamNetworkConnectionP2P::P2PInternalAcceptConnection( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::ProcessSNPPing( int msPing, RecvPacketContext_t &ctx )
{ __builtin_trap() /* STUB: not implemented */; }

int64 CSteamNetworkConnectionP2P::_APISendMessageToConnection( CSteamNetworkingMessage *pMsg, SteamNetworkingMicroseconds usecNow, bool *pbThinkImmediately )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionP2P::BSupportsSymmetricMode()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::TransportEndToEndConnectivityChanged( CConnectionTransportP2PBase *pTransport, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::ConnectionStateChanged( ESteamNetworkingConnectionState eOldState )
{ __builtin_trap() /* STUB: not implemented */; }

// If nothing scheduled, check RTOs.  If we have something scheduled,
// wait for the timer. The timer is short and designed to avoid
// a blast, so let it do its job.
SteamNetworkingMicroseconds CSteamNetworkConnectionP2P::GetSignalReliableRTO()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::ThinkConnection( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::ThinkSelectTransport( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::SelectTransport( CConnectionTransportP2PBase *pTransportP2P, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::UpdateTransportSummaries( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

SteamNetworkingMicroseconds CSteamNetworkConnectionP2P::ThinkConnection_ClientConnecting( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

SteamNetworkingMicroseconds CSteamNetworkConnectionP2P::CheckWaitForInitialRoutingReady( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }


SteamNetworkingMicroseconds CSteamNetworkConnectionP2P::ThinkConnection_FindingRoute( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::QueueSendConnectOKSignal()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::SendConnectionClosedSignal( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::SendNoConnectionSignal( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionP2P::SetRendezvousCommonFieldsAndSendSignal( CMsgSteamNetworkingP2PRendezvous &msg, SteamNetworkingMicroseconds usecNow, const char *pszDebugReason )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::PopulateRendezvousMsgWithTransportInfo( CMsgSteamNetworkingP2PRendezvous &msg, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionP2P::ProcessSignal( const CMsgSteamNetworkingP2PRendezvous &msg, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::ProcessSignal_ConnectOK( const CMsgSteamNetworkingP2PRendezvous_ConnectOK &msgConnectOK, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

ESteamNetConnectionEnd CSteamNetworkConnectionP2P::CheckRemoteCert( const CertAuthScope *pCACertAuthScope, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::QueueSignalReliableMessage( CMsgSteamNetworkingP2PRendezvous_ReliableMessage &&msg, const char *pszDebug )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::ScheduleSendSignal( const char *pszReason )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionP2P::PeerSelectedTransportChanged()
{ __builtin_trap() /* STUB: not implemented */; }

#ifdef STEAMNETWORKINGSOCKETS_ENABLE_DIAGNOSTICSUI

void CSteamNetworkConnectionP2P::ConnectionPopulateDiagnostics( ESteamNetworkingConnectionState eOldState, CGameNetworkingUI_ConnectionState &msgConnectionState, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

#endif

/////////////////////////////////////////////////////////////////////////////
//
// CSteamNetworkingSockets CConnectionTransportP2PBase
//
/////////////////////////////////////////////////////////////////////////////

CConnectionTransportP2PBase::CConnectionTransportP2PBase( const char *pszDebugName, CConnectionTransport *pSelfBase )
: m_pszP2PTransportDebugName( pszDebugName )
, m_pSelfAsConnectionTransport( pSelfBase )
{ __builtin_trap() /* STUB: not implemented */; }

CConnectionTransportP2PBase::~CConnectionTransportP2PBase()
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PBase::P2PTransportTrackSentEndToEndPingRequest( SteamNetworkingMicroseconds usecNow, bool bAllowDelayedReply )
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PBase::P2PTransportThink( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PBase::P2PTransportEndToEndConnectivityNotConfirmed( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransportP2PBase::P2PTransportEndToEndConnectivityConfirmed( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

SteamNetworkingMicroseconds CConnectionTransportP2PBase::CalcTotalTimeSelected( SteamNetworkingMicroseconds usecNow ) const
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// CSteamNetworkingSockets P2P stuff
//
/////////////////////////////////////////////////////////////////////////////

HSteamListenSocket CSteamNetworkingSockets::CreateListenSocketP2P( int nLocalVirtualPort, int nOptions, const SteamNetworkingConfigValue_t *pOptions )
{ __builtin_trap() /* STUB: not implemented */; }

HSteamListenSocket CSteamNetworkingSockets::CreateListenSocketP2PFakeIP( int idxFakePort, int nOptions, const SteamNetworkingConfigValue_t *pOptions )
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkListenSocketP2P *CSteamNetworkingSockets::InternalCreateListenSocketP2P( int nLocalVirtualPort, int nOptions, const SteamNetworkingConfigValue_t *pOptions )
{ __builtin_trap() /* STUB: not implemented */; }

HSteamNetConnection CSteamNetworkingSockets::ConnectP2P( const SteamNetworkingIdentity &identityRemote, int nRemoteVirtualPort, int nOptions, const SteamNetworkingConfigValue_t *pOptions )
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkConnectionBase *CSteamNetworkingSockets::InternalConnectP2PDefaultSignaling(
	const SteamNetworkingIdentity &identityRemote,
	int nRemoteVirtualPort,
	int nOptions, const SteamNetworkingConfigValue_t *pOptions,
	ConnectionScopeLock &scopeLock
)
{ __builtin_trap() /* STUB: not implemented */; }

HSteamNetConnection CSteamNetworkingSockets::ConnectP2PCustomSignaling( ISteamNetworkingConnectionSignaling *pSignaling, const SteamNetworkingIdentity *pPeerIdentity, int nRemoteVirtualPort, int nOptions, const SteamNetworkingConfigValue_t *pOptions )
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkConnectionBase *CSteamNetworkingSockets::InternalConnectP2P(
	ISteamNetworkingConnectionSignaling *pSignaling,
	const SteamNetworkingIdentity *pPeerIdentity,
	int nRemoteVirtualPort,
	int nOptions, const SteamNetworkingConfigValue_t *pOptions,
	ConnectionScopeLock &scopeLock
)
{ __builtin_trap() /* STUB: not implemented */; }

static void SendP2PRejection( ISteamNetworkingSignalingRecvContext *pContext, SteamNetworkingIdentity &identityPeer, const CMsgSteamNetworkingP2PRendezvous &msg, int nEndReason, const char *fmt, ... )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkingSockets::ReceivedP2PCustomSignal( const void *pMsg, int cbMsg, ISteamNetworkingSignalingRecvContext *pContext )
{ __builtin_trap() /* STUB: not implemented */; }

// Compare connections initiated by two peers, and make a decision
// which one should take priority.  We use the Connection IDs as the
// first discriminator, and we do it in a "rock-paper-scissors" sort
// of a way, such that all IDs are equally likely to win if you don't
// know the other ID, and a malicious client has no strategy for
// influencing the outcome to achieve any particular end.
//
// <0: A should be the "client"
// >0: B should be the "client"
// 0: cannot choose.  (*exceedingly* rare)
static int CompareSymmetricConnections( uint32 nConnectionIDA, const std::string &sTieBreakerA, uint32 nConnectionIDB, const std::string &sTieBreakerB )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkingSockets::InternalReceivedP2PSignal( const CMsgSteamNetworkingP2PRendezvous &msg, ISteamNetworkingSignalingRecvContext *pContext, bool bDefaultSignaling )
{ __builtin_trap() /* STUB: not implemented */; }

} // namespace SteamNetworkingSocketsLib
