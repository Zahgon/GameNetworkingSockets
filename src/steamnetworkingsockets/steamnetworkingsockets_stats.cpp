//====== Copyright Valve Corporation, All rights reserved. ====================

#include <atomic>
#include <tier1/utlbuffer.h>
#include "steamnetworking_statsutils.h"

// !KLUDGE! For SteamNetworkingSockets_GetLocalTimestamp
#ifdef IS_STEAMDATAGRAMROUTER
	#include "router/sdr.h"
#else
	#include "clientlib/steamnetworkingsockets_lowlevel.h"
#endif

// Must be the last include
#include <tier0/memdbgon.h>

using namespace SteamNetworkingSocketsLib;

///////////////////////////////////////////////////////////////////////////////
//
// LinkStatsTracker
//
///////////////////////////////////////////////////////////////////////////////


void SteamDatagramLinkInstantaneousStats::Clear()
{ __builtin_trap() /* STUB: not implemented */; }

void SteamDatagramLinkLifetimeStats::Clear()
{ __builtin_trap() /* STUB: not implemented */; }

void SteamDatagramLinkStats::Clear()
{ __builtin_trap() /* STUB: not implemented */; }


void PingTracker::Reset()
{ __builtin_trap() /* STUB: not implemented */; }

void PingTracker::ReceivedPing( int nPingMS, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

int PingTracker::WorstPingInRecentSample() const
{ __builtin_trap() /* STUB: not implemented */; }

LinkStatsTrackerBase::~LinkStatsTrackerBase()
{ __builtin_trap() /* STUB: not implemented */; }

void CPossibleOutOfOrderPacket::Destroy()
{ __builtin_trap() /* STUB: not implemented */; }

void CPossibleOutOfOrderPacket::Detach()
{ __builtin_trap() /* STUB: not implemented */; }

void CPossibleOutOfOrderPacket::DoDestroy()
{ __builtin_trap() /* STUB: not implemented */; }

void CPossibleOutOfOrderPacket::SetOwner( LinkStatsTrackerBase *pOwner )
{ __builtin_trap() /* STUB: not implemented */; }

CPossibleOutOfOrderPacket::~CPossibleOutOfOrderPacket()
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerBase::InitInternal( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerBase::SetActivityLevelInternal( ELinkActivityLevel eActivityLevel, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerBase::StartNextInterval( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerBase::UpdateInterval( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerBase::InitMaxRecvPktNum( int64 nPktNum )
{ __builtin_trap() /* STUB: not implemented */; }

std::string LinkStatsTrackerBase::RecvPktNumStateDebugString() const
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerBase::InternalProcessSequencedPacket_OutOfOrder( int64 nPktNum )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerBase::ProcessSequencedPacket_OutOfOrderCorrected()
{ __builtin_trap() /* STUB: not implemented */; }

bool LinkStatsTrackerBase::BCheckHaveDataToSendInstantaneous( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

bool LinkStatsTrackerBase::BCheckHaveDataToSendLifetime( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

int LinkStatsTrackerBase::GetStatsSendNeed( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

const char *LinkStatsTrackerBase::InternalGetSendStatsReasonOrUpdateNextThinkTime( SteamNetworkingMicroseconds usecNow, const char *const arpszReasonStrings[4], SteamNetworkingMicroseconds &inOutNextThinkTime )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerBase::PopulateMessage( int nNeedFlags, CMsgSteamDatagramConnectionQuality &msg, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerBase::PopulateLifetimeMessage( CMsgSteamDatagramLinkLifetimeStats &msg )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerBase::TrackSentMessageExpectingReply( SteamNetworkingMicroseconds usecNow, bool bAllowDelayedReply )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerBase::GetInstantaneousStats( SteamDatagramLinkInstantaneousStats &s ) const
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerBase::GetLifetimeStats( SteamDatagramLinkLifetimeStats &s ) const
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerBase::GetLinkStats( SteamDatagramLinkStats &s, SteamNetworkingMicroseconds usecNow ) const
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerEndToEnd::InitInternal( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerEndToEnd::StartNextSpeedInterval( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerEndToEnd::UpdateSpeedInterval( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerEndToEnd::UpdateSpeeds( int nTXSpeed, int nRXSpeed )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsTrackerEndToEnd::GetLifetimeStats( SteamDatagramLinkLifetimeStats &s ) const
{ __builtin_trap() /* STUB: not implemented */; }

namespace SteamNetworkingSocketsLib
{

void LinkStatsInstantaneousStructToMsg( const SteamDatagramLinkInstantaneousStats &s, CMsgSteamDatagramLinkInstantaneousStats &msg )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsInstantaneousMsgToStruct( const CMsgSteamDatagramLinkInstantaneousStats &msg, SteamDatagramLinkInstantaneousStats &s )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsLifetimeStructToMsg( const SteamDatagramLinkLifetimeStats &s, CMsgSteamDatagramLinkLifetimeStats &msg )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsLifetimeMsgToStruct( const CMsgSteamDatagramLinkLifetimeStats &msg, SteamDatagramLinkLifetimeStats &s )
{ __builtin_trap() /* STUB: not implemented */; }

static void PrintPct( char (&szBuf)[32], float flPct )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsPrintInstantaneousToBuf( const char *pszLeader, const SteamDatagramLinkInstantaneousStats &stats, CUtlBuffer &buf )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsPrintLifetimeToBuf( const char *pszLeader, const SteamDatagramLinkLifetimeStats &stats, CUtlBuffer &buf )
{ __builtin_trap() /* STUB: not implemented */; }

void LinkStatsPrintToBuf( const char *pszLeader, const SteamDatagramLinkStats &stats, CUtlBuffer &buf )
{ __builtin_trap() /* STUB: not implemented */; }

///////////////////////////////////////////////////////////////////////////////
//
// SteamNetworkingDetailedConnectionStatus
//
///////////////////////////////////////////////////////////////////////////////

void SteamNetworkingDetailedConnectionStatus::Clear()
{ __builtin_trap() /* STUB: not implemented */; }

int SteamNetworkingDetailedConnectionStatus::Print( char *pszBuf, int cbBuf )
{ __builtin_trap() /* STUB: not implemented */; }

} // namespace SteamNetworkingSocketsLib
