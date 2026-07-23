//====== Copyright Valve Corporation, All rights reserved. ====================

#include "csteamnetworkingmessages.h"
#include "csteamnetworkingsockets.h"
#include "steamnetworkingsockets_p2p.h"
#include "../steamnetworkingsockets_internal.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

// Make sure we're enabled
#ifdef STEAMNETWORKINGSOCKETS_ENABLE_STEAMNETWORKINGMESSAGES

// FIXME TODO:
// * Need to clear P2P error when we start connecting or get a successful result
// * When we get P2P error callback from steam, need to flow that back up through to the session
// * Handle race condition when we try to send a message right as the connection is timing out
// * Nuke interface when higher level Kill calls are made
// * Only do kludge to always send early messages as reliable on old code, not new code.

// Put everything in a namespace, so we don't violate the one definition rule
namespace SteamNetworkingSocketsLib {

// Messages sent using the ISteamnNetworkingMessages interface are prepended
// internally by a small internal header
#pragma pack(push,1)
struct P2PMessageHeader
{
	uint8 m_nFlags;
	int m_nToChannel;
};
#pragma pack(pop)
COMPILE_TIME_ASSERT( sizeof(P2PMessageHeader) == 5 );
COMPILE_TIME_ASSERT( k_cbMaxSteamNetworkingSocketsMessageSizeSend + sizeof(P2PMessageHeader) <= k_cbMaxSteamNetworkingSocketsMessageSizeSend_Internal );

const SteamNetworkingMicroseconds k_usecSteamNetworkingP2PSessionIdleTimeout = 3*60*k_nMillion;
const int k_ESteamNetConnectionEnd_P2P_SessionClosed = k_ESteamNetConnectionEnd_App_Min + 1;
const int k_ESteamNetConnectionEnd_P2P_SessionIdleTimeout = k_ESteamNetConnectionEnd_App_Min + 2;

// These tables are protected by global lock
// FIXME - do they have to be?  We could probably use the table lock
// so that most API calls to existing sessions don't need to take
// the global lock
static CUtlHashMap<HSteamNetConnection,CMessagesEndPointSession*,std::equal_to<HSteamNetConnection>,std::hash<HSteamNetConnection>> g_mapSessionsByConnection;

/////////////////////////////////////////////////////////////////////////////
//
// CSteamNetworkingSockets
//
/////////////////////////////////////////////////////////////////////////////

CSteamNetworkingMessages *CSteamNetworkingSockets::GetSteamNetworkingMessages()
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// CMessagesEndPoint
//
/////////////////////////////////////////////////////////////////////////////

CMessagesEndPoint::CMessagesEndPoint( CSteamNetworkingSockets &steamNetworkingSockets, int nLocalVirtualPort )
: m_steamNetworkingSockets( steamNetworkingSockets )
, m_nLocalVirtualPort( nLocalVirtualPort )
{ __builtin_trap() /* STUB: not implemented */; }

CMessagesEndPoint::~CMessagesEndPoint()
{ __builtin_trap() /* STUB: not implemented */; }

bool CMessagesEndPoint::BInit()
{ __builtin_trap() /* STUB: not implemented */; }

bool CMessagesEndPoint::BCreateListenSocket()
{ __builtin_trap() /* STUB: not implemented */; }

void CMessagesEndPoint::FreeResources()
{ __builtin_trap() /* STUB: not implemented */; }

void CMessagesEndPoint::DestroyMessagesEndPoint()
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// MessagesEndPointSession
//
/////////////////////////////////////////////////////////////////////////////

CMessagesEndPointSession::CMessagesEndPointSession(
	const SteamNetworkingIdentity &identityRemote,
	CMessagesEndPoint &endPoint )
	: ILockableThinker<ConnectionLock>( endPoint.m_sharedConnectionLock )
	, m_identityRemote( identityRemote )
	, m_messageEndPointOwner( endPoint )
{ __builtin_trap() /* STUB: not implemented */; }

CMessagesEndPointSession::~CMessagesEndPointSession()
{ __builtin_trap() /* STUB: not implemented */; }

void CMessagesEndPointSession::MarkUsed( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CMessagesEndPointSession::ScheduleThink()
{ __builtin_trap() /* STUB: not implemented */; }

void CMessagesEndPointSession::UnlinkFromInactiveConnections()
{ __builtin_trap() /* STUB: not implemented */; }

void CMessagesEndPointSession::UnlinkConnectionNow( CSteamNetworkConnectionBase *pConn )
{ __builtin_trap() /* STUB: not implemented */; }

void CMessagesEndPointSession::SessionConnectionStateChanged( CSteamNetworkConnectionBase *pConn, ESteamNetworkingConnectionState eOldState )
{ __builtin_trap() /* STUB: not implemented */; }

void CMessagesEndPointSession::ActiveConnectionStateChanged()
{ __builtin_trap() /* STUB: not implemented */; }

void CMessagesEndPointSession::SetActiveConnection( CSteamNetworkConnectionBase *pConn, ConnectionScopeLock &connectionLock )
{ __builtin_trap() /* STUB: not implemented */; }

void CMessagesEndPointSession::ClearActiveConnection()
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// CSteamNetworkingMessages
//
/////////////////////////////////////////////////////////////////////////////

CSteamNetworkingMessages::Channel::Channel()
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkingMessages::Channel::~Channel()
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkingMessages::CSteamNetworkingMessages( CSteamNetworkingSockets &steamNetworkingSockets )
: CMessagesEndPoint( steamNetworkingSockets, k_nVirtualPort_Messages )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkingMessages::BInit()
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingMessages::FreeResources()
{ __builtin_trap() /* STUB: not implemented */; }


CSteamNetworkingMessages::~CSteamNetworkingMessages()
{ __builtin_trap() /* STUB: not implemented */; }

EResult CSteamNetworkingMessages::SendMessageToUser( const SteamNetworkingIdentity &identityRemote, const void *pubData, uint32 cubData, int nSendFlags, int nRemoteChannel )
{ __builtin_trap() /* STUB: not implemented */; }

int CSteamNetworkingMessages::ReceiveMessagesOnChannel( int nLocalChannel, SteamNetworkingMessage_t **ppOutMessages, int nMaxMessages )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkingMessages::AcceptSessionWithUser( const SteamNetworkingIdentity &identityRemote )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkingMessages::CloseSessionWithUser( const SteamNetworkingIdentity &identityRemote )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkingMessages::CloseChannelWithUser( const SteamNetworkingIdentity &identityRemote, int nChannel )
{ __builtin_trap() /* STUB: not implemented */; }

ESteamNetworkingConnectionState CSteamNetworkingMessages::GetSessionConnectionInfo( const SteamNetworkingIdentity &identityRemote, SteamNetConnectionInfo_t *pConnectionInfo, SteamNetConnectionRealTimeStatus_t *pRealTimeStatus )
{ __builtin_trap() /* STUB: not implemented */; }

SteamNetworkingMessagesSession *CSteamNetworkingMessages::FindSession( const SteamNetworkingIdentity &identityRemote, ConnectionScopeLock &connectionLock )
{ __builtin_trap() /* STUB: not implemented */; }

SteamNetworkingMessagesSession *CSteamNetworkingMessages::FindOrCreateSession( const SteamNetworkingIdentity &identityRemote, ConnectionScopeLock &connectionLock )
{ __builtin_trap() /* STUB: not implemented */; }

CSteamNetworkingMessages::Channel *CSteamNetworkingMessages::FindOrCreateChannel( int nChannel )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingMessages::DestroySession( const SteamNetworkingIdentity &identityRemote )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkingMessages::BHandleNewIncomingConnection( CSteamNetworkConnectionBase *pConn, ConnectionScopeLock &connectionLock )
{ __builtin_trap() /* STUB: not implemented */; }

#ifdef DBGFLAG_VALIDATE

void CSteamNetworkingMessages::Validate( CValidator &validator, const char *pchName )
{ __builtin_trap() /* STUB: not implemented */; }

#endif

/////////////////////////////////////////////////////////////////////////////
//
// SteamNetworkingMessagesSession
//
/////////////////////////////////////////////////////////////////////////////

SteamNetworkingMessagesSession::SteamNetworkingMessagesSession( const SteamNetworkingIdentity &identityRemote, CSteamNetworkingMessages &steamNetworkingMessages )
: CMessagesEndPointSession( identityRemote, steamNetworkingMessages )
{ __builtin_trap() /* STUB: not implemented */; }

SteamNetworkingMessagesSession::~SteamNetworkingMessagesSession()
{ __builtin_trap() /* STUB: not implemented */; }

void SteamNetworkingMessagesSession::CloseConnection( int nReason, const char *pszDebug )
{ __builtin_trap() /* STUB: not implemented */; }

void SteamNetworkingMessagesSession::UpdateConnectionInfo()
{ __builtin_trap() /* STUB: not implemented */; }

void SteamNetworkingMessagesSession::SetActiveConnection( CSteamNetworkConnectionBase *pConn, ConnectionScopeLock &connectionLock )
{ __builtin_trap() /* STUB: not implemented */; }

void SteamNetworkingMessagesSession::ActiveConnectionStateChanged()
{ __builtin_trap() /* STUB: not implemented */; }

void SteamNetworkingMessagesSession::CheckConnection( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void SteamNetworkingMessagesSession::Think( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

static void FreeMessageDataWithP2PMessageHeader( SteamNetworkingMessage_t *pMsg )
{ __builtin_trap() /* STUB: not implemented */; }

void SteamNetworkingMessagesSession::ReceivedMessage( CSteamNetworkingMessage *pMsg, CSteamNetworkConnectionBase *pConn )
{ __builtin_trap() /* STUB: not implemented */; }

#ifdef DBGFLAG_VALIDATE

void SteamNetworkingMessagesSession::Validate( CValidator &validator, const char *pchName )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkingMessages::ValidateStatics( CValidator &validator )
{ __builtin_trap() /* STUB: not implemented */; }

#endif

} // namespace SteamNetworkingSocketsLib
using namespace SteamNetworkingSocketsLib;

#endif // #ifdef STEAMNETWORKINGSOCKETS_ENABLE_STEAMNETWORKINGMESSAGES
