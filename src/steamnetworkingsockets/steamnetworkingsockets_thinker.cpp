//====== Copyright Valve Corporation, All rights reserved. ====================

#ifdef __GNUC__
	// src/public/tier0/basetypes.h:104:30: error: assuming signed overflow does not occur when assuming that (X + c) < X is always false [-Werror=strict-overflow]
	// current steamrt:scout gcc "g++ (SteamRT 4.8.4-1ubuntu15~12.04+steamrt1.2+srt1) 4.8.4" requires this at the top due to optimizations
	#pragma GCC diagnostic ignored "-Wstrict-overflow"
#endif

#include <tier1/utlpriorityqueue.h>

#include "steamnetworkingsockets_thinker.h"

#ifdef IS_STEAMDATAGRAMROUTER
	#include "router/sdr.h"
#else
	#include "clientlib/steamnetworkingsockets_lowlevel.h"
#endif

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

namespace SteamNetworkingSocketsLib {

/////////////////////////////////////////////////////////////////////////////
//
// Periodic processing
//
/////////////////////////////////////////////////////////////////////////////

struct ThinkerLess
{
	bool operator()( const IThinker *a, const IThinker *b ) const
	{ __builtin_trap() /* STUB: not implemented */; }
};
class ThinkerSetIndex
{
public:
	static void SetIndex( IThinker *p, int idx, void *pContext ) { __builtin_trap() /* STUB: not implemented */; }
};

static CUtlPriorityQueue<IThinker*,ThinkerLess,ThinkerSetIndex> s_queueThinkers;

IThinker::IThinker()
: m_usecNextThinkTime( k_nThinkTime_Never )
, m_queueIndex( -1 )
{ __builtin_trap() /* STUB: not implemented */; }

IThinker::~IThinker()
{ __builtin_trap() /* STUB: not implemented */; }

#ifdef __GNUC__
	// older steamrt:scout gcc requires this also, probably getting confused by unbalanced push/pop
	#pragma GCC diagnostic ignored "-Wstrict-overflow"
#endif

#ifdef IS_STEAMDATAGRAMROUTER
struct ShortDurationLock { inline void lock() {}; inline void unlock() {}; };
static ShortDurationLock s_mutexThinkerTable;
#else
static ShortDurationLock s_mutexThinkerTable( "thinker", ShortDurationLock::k_nOrder_Max ); // We do sometimes take another lock, but it is always a "try"
#endif

// Base class isn't lockable
bool IThinker::TryLock() const { __builtin_trap() /* STUB: not implemented */; }

void IThinker::InternalEnsureMinThinkTime( SteamNetworkingMicroseconds usecTargetThinkTime )
{ __builtin_trap() /* STUB: not implemented */; }

ATTR_NO_SANITIZE_THREAD void IThinker::SetNextThinkTime( SteamNetworkingMicroseconds usecTargetThinkTime )
{ __builtin_trap() /* STUB: not implemented */; }

ATTR_NO_SANITIZE_THREAD void IThinker::EnsureMinThinkTime( SteamNetworkingMicroseconds usecTargetThinkTime )
{ __builtin_trap() /* STUB: not implemented */; }

void IThinker::InternalSetNextThinkTime( SteamNetworkingMicroseconds usecTargetThinkTime )
{ __builtin_trap() /* STUB: not implemented */; }

SteamNetworkingMicroseconds IThinker::Thinker_GetNextScheduledThinkTime()
{ __builtin_trap() /* STUB: not implemented */; }

void IThinker::Thinker_ProcessThinkers()
{ __builtin_trap() /* STUB: not implemented */; }

#ifdef DBGFLAG_VALIDATE
void Thinker_ValidateStatics( CValidator &validator )
{ __builtin_trap() /* STUB: not implemented */; }

void IThinker::Validate( CValidator &validator, const char *pchName )
{ __builtin_trap() /* STUB: not implemented */; }

#endif

} // namespace SteamNetworkingSocketsLib

