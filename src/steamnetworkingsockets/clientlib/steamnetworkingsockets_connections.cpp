//====== Copyright Valve Corporation, All rights reserved. ====================

#include <time.h>

#include <steam/isteamnetworkingsockets.h>
#include "steamnetworkingsockets_connections.h"
#include "steamnetworkingsockets_lowlevel.h"
#include "../steamnetworkingsockets_certstore.h"
#include "csteamnetworkingsockets.h"
#include "crypto.h"

#include "tier0/memdbgoff.h"

#ifdef STEAMNETWORKINGSOCKETS_ENABLE_STEAMNETWORKINGMESSAGES
	#include "csteamnetworkingmessages.h"
#endif

#ifdef STEAMNETWORKINGSOCKETS_ENABLE_DIAGNOSTICSUI
	#include "../../common/steammessages_gamenetworkingui.pb.h"
#endif

#ifdef STEAMNETWORKINGSOCKETS_ENABLE_FAKEIP
	#include <steam/steamnetworkingfakeip.h>
#endif

#include <tier0/valve_tracelogging.h> // Includes windows.h :(  Include this last before memdbgon

TRACELOGGING_DECLARE_PROVIDER( HTraceLogging_SteamNetworkingSockets );

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

#ifdef __GNUC__
	// error: assuming signed overflow does not occur when assuming that (X + c) < X is always false [-Werror=strict-overflow]
	// current steamrt:scout gcc "g++ (SteamRT 4.8.4-1ubuntu15~12.04+steamrt1.2+srt1) 4.8.4" requires this at the top due to optimizations
	#pragma GCC diagnostic ignored "-Wstrict-overflow"
#endif

// Put everything in a namespace, so we don't violate the one definition rule
namespace SteamNetworkingSocketsLib {

const int k_nMaxRecentLocalConnectionIDs = 256;
static CUtlVectorFixed<uint16,k_nMaxRecentLocalConnectionIDs> s_vecRecentLocalConnectionIDs;

/// Check if we've sent a "spam reply", meaning a reply to an incoming
/// message that could be random spoofed garbage.  Returns false if we've
/// recently sent one and cannot send any more right now without risking
/// being taken advantage of.  Returns true if we haven't sent too many
/// such packets recently, and it's OK to send one now.  (If true is returned,
/// it's assumed that you will send one.)
bool BCheckGlobalSpamReplyRateLimit( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

// Hack code used to generate C++ code to add a new CA key to the table above
//void KludgePrintPublicKey()
//{
//	CECSigningPublicKey key;
//	char *x = strdup( "ssh-ed25519 AAAAC3NzaC1lZDI1NTE5AAAAIJrsoE4XUc5iaNVpACyh4fobLbwm02tOo6AIOtNygpuE" );
//	DbgVerify( key.LoadFromAndWipeBuffer( x, strlen(x) ) );
//	CUtlStringBuilder bufText;
//	for ( uint32 i = 0 ; i < key.GetLength() ; ++i )
//	{
//		bufText.AppendFormat("\\x%02x", key.GetData()[i] );
//	}
//	SHA256Digest_t digest;
//	CCrypto::GenerateSHA256Digest( key.GetData(), key.GetLength(), &digest );
//	SpewWarning( "TrustedKey( %llullu, \"%s\" )\n", LittleQWord( *(uint64*)&digest ), bufText.String() );
//}

/////////////////////////////////////////////////////////////////////////////
//
// Message storage
//
/////////////////////////////////////////////////////////////////////////////

void CSteamNetworkingMessage::DefaultFreeData( SteamNetworkingMessage_t *pMsg )
{ __builtin_trap() /* STUB: not implemented */; }


void CSteamNetworkingMessage::ReleaseFunc( SteamNetworkingMessage_t *pIMsg )
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkingMessage *CSteamNetworkingMessage::New( uint32 cbSize )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingMessage::Unlink()
{ __builtin_trap() /* STUB: not implemented */; }

ShortDurationLock g_lockAllRecvMessageQueues( "all_recv_msg_queue", LockDebugInfo::k_nOrder_Max ); // Never take another lock while holding this

void SteamNetworkingMessageQueue::AssertLockHeld() const
{ __builtin_trap() /* STUB: not implemented */; }

void SteamNetworkingMessageQueue::PurgeMessages()
{ __builtin_trap() /* STUB: not implemented */; }

int SteamNetworkingMessageQueue::RemoveMessages( SteamNetworkingMessage_t **ppOutMessages, int nMaxMessages )
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// CSteamNetworkPollGroup
//
/////////////////////////////////////////////////////////////////////////////

CSteamNetworkPollGroup::CSteamNetworkPollGroup( CSteamNetworkingSockets *pInterface )
: m_pSteamNetworkingSocketsInterface( pInterface )
, m_hPollGroupSelf( k_HSteamListenSocket_Invalid )
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkPollGroup::~CSteamNetworkPollGroup()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkPollGroup::AssignHandleAndAddToGlobalTable()
{ __builtin_trap() /* STUB: not implemented */; }


/////////////////////////////////////////////////////////////////////////////
//
// CSteamNetworkListenSocketBase
//
/////////////////////////////////////////////////////////////////////////////

CSteamNetworkListenSocketBase::CSteamNetworkListenSocketBase( CSteamNetworkingSockets *pSteamNetworkingSocketsInterface )
: m_hListenSocketSelf( k_HSteamListenSocket_Invalid )
, m_pSteamNetworkingSocketsInterface( pSteamNetworkingSocketsInterface )
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkListenSocketBase::~CSteamNetworkListenSocketBase()
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkListenSocketBase::BInitListenSocketCommon( int nOptions, const SteamNetworkingConfigValue_t *pOptions, SteamDatagramErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkListenSocketBase::Destroy()
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkListenSocketBase::APIGetAddress( SteamNetworkingIPAddr *pAddress )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkListenSocketBase::BSupportsSymmetricMode()
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkListenSocketBase::BAddChildConnection( CSteamNetworkConnectionBase *pConn, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkListenSocketBase::AboutToDestroyChildConnection( CSteamNetworkConnectionBase *pConn )
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// Abstract connection classes
//
/////////////////////////////////////////////////////////////////////////////

CSteamNetworkConnectionBase::CSteamNetworkConnectionBase( CSteamNetworkingSockets *pSteamNetworkingSocketsInterface, ConnectionScopeLock &scopeLock )
: ILockableThinker( m_defaultLock )
, m_pSteamNetworkingSocketsInterface( pSteamNetworkingSocketsInterface )
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkConnectionBase::~CSteamNetworkConnectionBase()
{ __builtin_trap() /* STUB: not implemented */; }

static std::vector<CSteamNetworkConnectionBase *> s_vecPendingDeleteConnections;
static ShortDurationLock s_lockPendingDeleteConnections( "connection_delete_queue", LockDebugInfo::k_nOrder_Max ); // Never take another lock while holding this

void CSteamNetworkConnectionBase::ConnectionQueueDestroy()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::ProcessDeletionList()
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransport::TransportDestroySelfNow()
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransport::TransportFreeResources()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::FreeResources()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::DestroyTransport()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::RemoveFromPollGroup()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::SetPollGroup( CSteamNetworkPollGroup *pPollGroup )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionBase::BInitConnection( SteamNetworkingMicroseconds usecNow, int nOptions, const SteamNetworkingConfigValue_t *pOptions, SteamDatagramErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionBase::BSupportsSymmetricMode()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::SetAppName( const char *pszName )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::SetDescription()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::InitConnectionCrypto( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::ClearCrypto()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::ClearLocalCrypto()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::RecvNonDataSequencedPacket( int64 nPktNum, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionBase::BThinkCryptoReady( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::InterfaceGotCert()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::SetLocalCert( const CMsgSteamDatagramCertificateSigned &msgSignedCert, const CECSigningPrivateKey &keyPrivate, bool bCertHasIdentity )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::SetCryptoCipherList()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::FinalizeLocalCrypto()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::SetLocalCertUnsigned()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::CertRequestFailed( ESteamNetConnectionEnd nConnectionEndReason, const char *pszMsg )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionBase::BRecvCryptoHandshake(
	const CMsgSteamDatagramCertificateSigned &msgCert,
	const CMsgSteamDatagramSessionCryptInfoSigned &msgSessionInfo,
	bool bServer )
{ __builtin_trap() /* STUB: not implemented */; }

ESteamNetConnectionEnd CSteamNetworkConnectionBase::RecvCryptoHandshake(
	const CMsgSteamDatagramCertificateSigned &msgCert,
	const CMsgSteamDatagramSessionCryptInfoSigned &msgSessionInfo,
	bool bServer,
	SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

ESteamNetConnectionEnd CSteamNetworkConnectionBase::FinishCryptoHandshake( bool bServer, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

EUnsignedCert CSteamNetworkConnectionBase::AllowLocalUnsignedCert()
{ __builtin_trap() /* STUB: not implemented */; }

EUnsignedCert CSteamNetworkConnectionBase::AllowRemoteUnsignedCert()
{ __builtin_trap() /* STUB: not implemented */; }

ESteamNetConnectionEnd CSteamNetworkConnectionBase::CheckRemoteCert( const CertAuthScope *pCACertAuthScope, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::SetUserData( int64 nUserData )
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransport::TransportConnectionStateChanged( ESteamNetworkingConnectionState eOldState )
{ __builtin_trap() /* STUB: not implemented */; }

bool CConnectionTransport::BCanSendEndToEndConnectRequest() const
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransport::SendEndToEndConnectRequest( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransport::TransportPopulateConnectionInfo( SteamNetConnectionInfo_t &info ) const
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransport::GetDetailedConnectionStatus( SteamNetworkingDetailedConnectionStatus &stats, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

#ifdef STEAMNETWORKINGSOCKETS_ENABLE_DIAGNOSTICSUI
void CConnectionTransport::TransportPopulateDiagnostics( CGameNetworkingUI_ConnectionState &msgConnectionState, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }
#endif

void CSteamNetworkConnectionBase::ConnectionPopulateInfo( SteamNetConnectionInfo_t &info ) const
{ __builtin_trap() /* STUB: not implemented */; }

EResult CSteamNetworkConnectionBase::APIGetRealTimeStatus( SteamNetConnectionRealTimeStatus_t *pStatus, int nLanes, SteamNetConnectionRealTimeLaneStatus_t *pLanes )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::APIGetDetailedConnectionStatus( SteamNetworkingDetailedConnectionStatus &stats, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

EResult CSteamNetworkConnectionBase::APISendMessageToConnection( const void *pData, uint32 cbData, int nSendFlags, int64 *pOutMessageNumber )
{ __builtin_trap() /* STUB: not implemented */; }

int64 CSteamNetworkConnectionBase::APISendMessageToConnection( CSteamNetworkingMessage *pMsg, SteamNetworkingMicroseconds usecNow, bool *pbThinkImmediately )
{ __builtin_trap() /* STUB: not implemented */; }

int64 CSteamNetworkConnectionBase::_APISendMessageToConnection( CSteamNetworkingMessage *pMsg, SteamNetworkingMicroseconds usecNow, bool *pbThinkImmediately )
{ __builtin_trap() /* STUB: not implemented */; }


EResult CSteamNetworkConnectionBase::APIFlushMessageOnConnection()
{ __builtin_trap() /* STUB: not implemented */; }

int CSteamNetworkConnectionBase::APIReceiveMessages( SteamNetworkingMessage_t **ppOutMessages, int nMaxMessages )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionBase::DecryptDataChunk( uint16 nWireSeqNum, int cbPacketSize, const void *pChunk, int cbChunk, RecvPacketContext_t &ctx )
{ __builtin_trap() /* STUB: not implemented */; }

EResult CSteamNetworkConnectionBase::APIAcceptConnection()
{ __builtin_trap() /* STUB: not implemented */; }

EResult CSteamNetworkConnectionBase::AcceptConnection( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::APICloseConnection( int nReason, const char *pszDebug, bool bEnableLinger )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::SetState( ESteamNetworkingConnectionState eNewState, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::ConnectionStateChanged( ESteamNetworkingConnectionState eOldState )
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkingMessage *CSteamNetworkConnectionBase::AllocateNewRecvMessage( uint32 cbSize, int nFlags, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionBase::ReceivedMessageData( const void *pData, int cbData, int idxLane, int64 nMsgNum, int nFlags, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionBase::ReceivedMessage( CSteamNetworkingMessage *pMsg )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::PostConnectionStateChangedCallback( ESteamNetworkingConnectionState eOldAPIState, ESteamNetworkingConnectionState eNewAPIState )
{ __builtin_trap() /* STUB: not implemented */; }

#ifdef STEAMNETWORKINGSOCKETS_ENABLE_DIAGNOSTICSUI
void CSteamNetworkConnectionBase::CheckScheduleDiagnosticsUpdateASAP()
{ __builtin_trap() /* STUB: not implemented */; }

// FIXME - Should we just move this into SteamNetConnectionInfo_t?
// Seems like maybe we should just provide a localized result directly
// there.
static const char *GetConnectionStateLocToken( ESteamNetworkingConnectionState eOldConnState,  ESteamNetworkingConnectionState eState, int nEndReason )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::ConnectionPopulateDiagnostics( ESteamNetworkingConnectionState eOldState, CGameNetworkingUI_ConnectionState &msgConnectionState, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

#endif

void CSteamNetworkConnectionBase::ConnectionState_ProblemDetectedLocally( ESteamNetConnectionEnd eReason, const char *pszFmt, ... )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::ConnectionState_FinWait()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::ConnectionState_ClosedByPeer( int nReason, const char *pszDebug )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionBase::BConnectionState_Connecting( SteamNetworkingMicroseconds usecNow, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::ConnectionState_Connected( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::ConnectionState_FindingRoute( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::CheckConnectionStateOrScheduleWakeUp( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::Think( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionBase::BReadyToExitLingerState() const
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::ThinkConnection( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::ProcessSNPPing( int msPing, RecvPacketContext_t &ctx )
{ __builtin_trap() /* STUB: not implemented */; }

SteamNetworkingMicroseconds CSteamNetworkConnectionBase::ThinkConnection_FindingRoute( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

SteamNetworkingMicroseconds CSteamNetworkConnectionBase::ThinkConnection_ClientConnecting( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::ConnectionTimedOut( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::ConnectionGuessTimeoutReason( ESteamNetConnectionEnd &nReasonCode, ConnectionEndDebugMsg &msg, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CConnectionTransport::TransportGuessTimeoutReason( ESteamNetConnectionEnd &nReasonCode, ConnectionEndDebugMsg &msg, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::UpdateSpeeds( int nTXSpeed, int nRXSpeed )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::UpdateMTUFromConfig( bool bForceRecalc )
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkConnectionP2P *CSteamNetworkConnectionBase::AsSteamNetworkConnectionP2P()
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// CSteamNetworkConnectionPipe
//
/////////////////////////////////////////////////////////////////////////////

bool CSteamNetworkConnectionPipe::APICreateSocketPair( CSteamNetworkingSockets *pSteamNetworkingSocketsInterface, CSteamNetworkConnectionPipe *pConn[2], const SteamNetworkingIdentity pPeerIdentity[2] )
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkConnectionPipe *CSteamNetworkConnectionPipe::CreateLoopbackConnection(
	CSteamNetworkingSockets *pClientInstance,
	int nOptions, const SteamNetworkingConfigValue_t *pOptions,
	CSteamNetworkListenSocketBase *pListenSocket, const SteamNetworkingIdentity &identityServerInitial,
	SteamNetworkingErrMsg &errMsg,
	ConnectionScopeLock &scopeLock
) { __builtin_trap() /* STUB: not implemented */; }

// All pipe connections share the same lock!
static ConnectionLock s_sharedPipeLock;

// We allow "infinity" data to be buffered in the pipe or sent in a single message
constexpr int k_cbPipeHugeSize = 0x10000000;

CSteamNetworkConnectionPipe::CSteamNetworkConnectionPipe( CSteamNetworkingSockets *pSteamNetworkingSocketsInterface, const SteamNetworkingIdentity &identity, ConnectionScopeLock &scopeLock, bool bUseFastPath )
: CSteamNetworkConnectionBase( pSteamNetworkingSocketsInterface, scopeLock )
, CConnectionTransport( *static_cast<CSteamNetworkConnectionBase*>( this ) ) // connection and transport object are the same
, m_pPartner( nullptr )
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkConnectionPipe::~CSteamNetworkConnectionPipe()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionPipe::GetConnectionTypeDescription( ConnectionTypeDescription_t &szDescription ) const
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionPipe::InitConnectionCrypto( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

EUnsignedCert CSteamNetworkConnectionPipe::AllowRemoteUnsignedCert()
{ __builtin_trap() /* STUB: not implemented */; }

EUnsignedCert CSteamNetworkConnectionPipe::AllowLocalUnsignedCert()
{ __builtin_trap() /* STUB: not implemented */; }

int CSteamNetworkConnectionPipe::GetMaxMessageSizeSend() const
{ __builtin_trap() /* STUB: not implemented */; }

int64 CSteamNetworkConnectionPipe::_APISendMessageToConnection( CSteamNetworkingMessage *pMsg, SteamNetworkingMicroseconds usecNow, bool *pbThinkImmediately )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionPipe::BBeginAccept( CSteamNetworkListenSocketBase *pListenSocket, SteamNetworkingMicroseconds usecNow, ConnectionScopeLock &scopeLock, SteamDatagramErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

EResult CSteamNetworkConnectionPipe::AcceptConnection( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionPipe::FakeSendStatsAndRecv( SteamNetworkingMicroseconds usecNow, int cbPktSize )
{ __builtin_trap() /* STUB: not implemented */; }

uint16 CSteamNetworkConnectionPipe::FakeSendStats( SteamNetworkingMicroseconds usecNow, int cbPktSize )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionPipe::FakeRecvStats( SteamNetworkingMicroseconds usecNow, int cbPktSize, uint16 nWirePktNum )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionPipe::SendEndToEndStatsMsg( EStatsReplyRequest eRequest, SteamNetworkingMicroseconds usecNow, const char *pszReason )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionPipe::BCanSendEndToEndConnectRequest() const
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionPipe::BCanSendEndToEndData() const
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionPipe::SendEndToEndConnectRequest( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionPipe::SendDataPacket( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

int CSteamNetworkConnectionPipe::SendEncryptedDataChunk( const void *pChunk, int cbChunk, SendPacketContext_t &ctx )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionPipe::TransportPopulateConnectionInfo( SteamNetConnectionInfo_t &info ) const
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionPipe::ConnectionStateChanged( ESteamNetworkingConnectionState eOldState )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionPipe::BSupportsSymmetricMode()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionPipe::DestroyTransport()
{ __builtin_trap() /* STUB: not implemented */; }

} // namespace SteamNetworkingSocketsLib
