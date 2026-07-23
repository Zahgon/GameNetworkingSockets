//====== Copyright Valve Corporation, All rights reserved. ====================
//
// Miscellaneous "low level" functionality for SteamNetworkingSockets.
//
// - Global lock (mutex) and lock debugging
// - Local timestamp clock
// - Memory allocator override
//
#include "steamnetworkingsockets_lowlevel.h"
#include "crypto.h"
#include <vstdlib/random.h>
#include <tier0/valve_tracelogging.h>

#if IsPosix()
	#include <pthread.h>
#endif

#include <tier0/memdbgon.h>

TRACELOGGING_DECLARE_PROVIDER( HTraceLogging_SteamNetworkingSockets );

using namespace SteamNetworkingSocketsLib;
namespace SteamNetworkingSocketsLib {

void ETW_LongOp( const char *opName, SteamNetworkingMicroseconds usec, const char *pszInfo )
{ __builtin_trap() /* STUB: not implemented */; }

void SeedWeakRandomGenerator()
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// Lock debugging / hygiene
//
/////////////////////////////////////////////////////////////////////////////

/// Global lock for all local data structures
static Lock<RecursiveTimedMutexImpl> s_mutexGlobalLock( "global", 0, LockDebugInfo::k_nOrder_Global );

// Threshold for the service-thread-specific *assert*
#ifdef __SANITIZE_THREAD__
SteamNetworkingMicroseconds s_usecServiceThreadLockWaitWarning = 300*1000;
#else
SteamNetworkingMicroseconds s_usecServiceThreadLockWaitWarning = 50*1000;
#endif


#if STEAMNETWORKINGSOCKETS_LOCK_DEBUG_LEVEL > 0

// By default, complain if we hold the lock for more than this long.
// TSan adds 10-20x overhead so the threshold is scaled up accordingly.
#ifdef __SANITIZE_THREAD__
constexpr SteamNetworkingMicroseconds k_usecDefaultLongLockHeldWarningThreshold = 5*1000*20;
#else
constexpr SteamNetworkingMicroseconds k_usecDefaultLongLockHeldWarningThreshold = 5*1000;
#endif

// Threshold for warning about waiting on any lock.
#ifdef __SANITIZE_THREAD__
static SteamNetworkingMicroseconds s_usecLockWaitWarningThreshold = 300*1000;
#else
static SteamNetworkingMicroseconds s_usecLockWaitWarningThreshold = 2*1000;
#endif

// Debug the locks active on the cu
struct ThreadLockDebugInfo
{
	static constexpr int k_nMaxHeldLocks = 8;
	static constexpr int k_nMaxTags = 32;

	int m_nHeldLocks = 0;
	int m_nTags = 0;

	SteamNetworkingMicroseconds m_usecLongLockWarningThreshold;
	SteamNetworkingMicroseconds m_usecIgnoreLongLockWaitTimeUntil;
	SteamNetworkingMicroseconds m_usecOuterLockStartTime; // Time when we started waiting on outermost lock (if we don't have it yet), or when we aquired the lock (if we have it)

	const LockDebugInfo *m_arHeldLocks[ k_nMaxHeldLocks ];
	struct Tag_t
	{
		const char *m_pszTag;
		int m_nCount;
	};
	Tag_t m_arTags[ k_nMaxTags ];

	inline void AddTag( const char *pszTag );
};

static void (*s_fLockAcquiredCallback)( const char *tags, SteamNetworkingMicroseconds usecWaited );
static void (*s_fLockHeldCallback)( const char *tags, SteamNetworkingMicroseconds usecWaited );

/// Get the per-thread debug info
static ThreadLockDebugInfo &GetThreadDebugInfo()
{ __builtin_trap() /* STUB: not implemented */; }

/// If non-NULL, add a "tag" to the lock journal for the current thread.
/// This is useful so that if we hold a lock for a long time, we can get
/// an idea what sorts of operations were taking a long time.
inline void ThreadLockDebugInfo::AddTag( const char *pszTag )
{ __builtin_trap() /* STUB: not implemented */; }

LockDebugInfo::~LockDebugInfo()
{ __builtin_trap() /* STUB: not implemented */; }

void LockDebugInfo::AboutToLock( bool bTry )
{ __builtin_trap() /* STUB: not implemented */; }

void LockDebugInfo::OnLocked( const char *pszTag )
{ __builtin_trap() /* STUB: not implemented */; }

void LockDebugInfo::AboutToUnlock()
{ __builtin_trap() /* STUB: not implemented */; }

void LockDebugInfo::_AssertHeldByCurrentThread( const char *pszFile, int line, const char *pszTag ) const
{ __builtin_trap() /* STUB: not implemented */; }

void SteamNetworkingGlobalLock::SetLongLockWarningThresholdMS( const char *pszTag, int msWarningThreshold )
{ __builtin_trap() /* STUB: not implemented */; }

void SteamNetworkingGlobalLock::_AssertHeldByCurrentThread( const char *pszFile, int line )
{ __builtin_trap() /* STUB: not implemented */; }

void SteamNetworkingGlobalLock::_AssertHeldByCurrentThread( const char *pszFile, int line, const char *pszTag )
{ __builtin_trap() /* STUB: not implemented */; }

void AssertGlobalLockHeldExactlyOnce()
{ __builtin_trap() /* STUB: not implemented */; }

#endif // #if STEAMNETWORKINGSOCKETS_LOCK_DEBUG_LEVEL > 0

void SteamNetworkingGlobalLock::Lock( const char *pszTag )
{ __builtin_trap() /* STUB: not implemented */; }

bool SteamNetworkingGlobalLock::TryLock( const char *pszTag, int msTimeout )
{ __builtin_trap() /* STUB: not implemented */; }

void SteamNetworkingGlobalLock::Unlock()
{ __builtin_trap() /* STUB: not implemented */; }

} // namespace SteamNetworkingSocketsLib

STEAMNETWORKINGSOCKETS_INTERFACE void SteamNetworkingSockets_SetLockWaitWarningThreshold( SteamNetworkingMicroseconds usecTheshold )
{ __builtin_trap() /* STUB: not implemented */; }

STEAMNETWORKINGSOCKETS_INTERFACE void SteamNetworkingSockets_SetLockAcquiredCallback( void (*callback)( const char *tags, SteamNetworkingMicroseconds usecWaited ) )
{ __builtin_trap() /* STUB: not implemented */; }

STEAMNETWORKINGSOCKETS_INTERFACE void SteamNetworkingSockets_SetLockHeldCallback( void (*callback)( const char *tags, SteamNetworkingMicroseconds usecWaited ) )
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// Local timestamp
//
/////////////////////////////////////////////////////////////////////////////

namespace SteamNetworkingSocketsLib {

static std::atomic<long long> s_usecTimeLastReturned;

// Start with an offset so that a timestamp of zero is always pretty far in the past.
// But round it up to nice round number, so that looking at timestamps in the debugger
// is easy to read.
const long long k_nInitialTimestampMin = k_nMillion*24*3600*30;
const long long k_nInitialTimestamp = 3000000000000ll;
COMPILE_TIME_ASSERT( 2000000000000ll < k_nInitialTimestampMin );
COMPILE_TIME_ASSERT( k_nInitialTimestampMin < k_nInitialTimestamp );
static std::atomic<long long> s_usecTimeOffset( k_nInitialTimestamp );

// Max delta allowed between GetLocalTimestamp calls before we clamp.
// Matches the service thread's max poll interval (k_msMaxPollWait * 1100us).
constexpr SteamNetworkingMicroseconds k_usecMaxTimestampDelta = 1100 * 1000;

// Defined in steamnetworkingsockets_socketthread.cpp
extern std::atomic<int> s_nLowLevelSupportRefCount;

} // namespace SteamNetworkingSocketsLib

SteamNetworkingMicroseconds SteamNetworkingSockets_GetLocalTimestamp()
{ __builtin_trap() /* STUB: not implemented */; }

/////////////////////////////////////////////////////////////////////////////
//
// memory override
//
/////////////////////////////////////////////////////////////////////////////

#include <tier0/memdbgoff.h>

#ifdef STEAMNETWORKINGSOCKETS_ENABLE_MEM_OVERRIDE

namespace SteamNetworkingSocketsLib {
static bool s_bHasAllocatedMemory = false;

static void* (*s_pfn_malloc)( size_t s ) = malloc;
static void (*s_pfn_free)( void *p ) = free;
static void* (*s_pfn_realloc)( void *p, size_t s ) = realloc;
}

void *SteamNetworkingSockets_Malloc( size_t s )
{ __builtin_trap() /* STUB: not implemented */; }

void *SteamNetworkingSockets_Realloc( void *p, size_t s )
{ __builtin_trap() /* STUB: not implemented */; }

void SteamNetworkingSockets_Free( void *p )
{ __builtin_trap() /* STUB: not implemented */; }

STEAMNETWORKINGSOCKETS_INTERFACE void SteamNetworkingSockets_SetCustomMemoryAllocator(
	void* (*pfn_malloc)( size_t s ),
	void (*pfn_free)( void *p ),
	void* (*pfn_realloc)( void *p, size_t s )
) { __builtin_trap() /* STUB: not implemented */; }
#endif
