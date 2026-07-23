//========= Copyright Valve Corporation, All rights reserved. ============//
#include "../public/tier0/platformtime.h"

#include <time.h>

#ifdef _WIN32
	#include "winlite.h"
	#include <errno.h>
#else
	#include <sys/time.h>
	#include <unistd.h>
	#if IsOSX()
		#include <mach/mach.h>
		#include <mach/mach_time.h>
	#endif

#endif

#if IsNintendoSwitch()
	#include "platformtime_nswitch.h"
#endif

BEGIN_TIER0_NAMESPACE

#if defined( _WIN32 ) || IsOSX() || IsNintendoSwitch()
	static uint64 g_TickFrequency;
	static double g_TickFrequencyDouble;
	static double g_TicksToUS;
#else
	//static constexpr uint64 g_TickFrequency = 1000000000;
	static constexpr double g_TickFrequencyDouble = 1.0e9;
	static constexpr double g_TicksToUS = 1.0e6 / g_TickFrequencyDouble;
#endif

// NOTE:
// If Plat_RelativeTicks, Plat_MSTime, etc. are called by a
// global constructor in another file then g_TickBase may be
// already initialized before executing the following line!
// InitTicks returns existing value of g_TickBase, if set.
static uint64 InitTicks();
static uint64 g_TickBase = InitTicks();

#ifdef _WIN32
static uint64 g_TickLastReturned_XPWorkaround;
#endif

static uint64 InitTicks()
{ __builtin_trap() /* STUB: not implemented */; }

uint64 Plat_RelativeTicks()
{ __builtin_trap() /* STUB: not implemented */; }

double Plat_FloatTime()
{ __builtin_trap() /* STUB: not implemented */; }

uint64 Plat_USTime()
{ __builtin_trap() /* STUB: not implemented */; }

END_TIER0_NAMESPACE
