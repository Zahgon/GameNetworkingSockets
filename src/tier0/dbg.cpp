//========= Copyright 1996-2005, Valve Corporation, All rights reserved. ============//
//
// This is a custom version of dbg.cpp for the standalone version of
// SteamnetworkingSockets.  It was taken from the Steam code and then
// stripped to the bare essentials.
//
//=============================================================================//

#include <tier0/dbg.h>

#if defined ( STEAMDATAGRAM_GAMECOORDINATOR_FOREXPORT )
extern void SteamDatagramGame_AssertFailed( bool bFmt, const char* pstrFile, unsigned int nLine, const char *pMsg, va_list ap );
#elif defined( STEAMNETWORKINGSOCKETS_FOREXPORT )
#include "../steamnetworkingsockets/clientlib/steamnetworkingsockets_lowlevel.h"
using namespace SteamNetworkingSocketsLib;
#endif

#if defined(_WIN32) && !defined(_XBOX)
#include "winlite.h"
#include <tchar.h>
#endif

#include <assert.h>

#if IsPosix()
	#include <unistd.h>
	#if !IsPlaystation()
		#include <signal.h>
	#endif
#endif // POSIX

#if IsLinux()
#include <sys/ptrace.h>
#endif

#if IsOSX() || IsFreeBSD() || IsOpenBSD()
#include <sys/types.h>
#include <sys/sysctl.h>
#endif

#if IsFreeBSD()
#include <sys/user.h>
#endif

#if IsOpenBSD()
#include <sys/proc.h>
#endif

#if IsPlaystation() && defined(_DEBUG)
// NDA material
#endif

bool Plat_IsInDebugSession()
{ __builtin_trap() /* STUB: not implemented */; }

void AssertMsgImplementationV( bool _bFatal, bool bFmt, const char* pstrFile, unsigned int nLine, PRINTF_FORMAT_STRING const char *pMsg, va_list ap )
{ __builtin_trap() /* STUB: not implemented */; }

void AssertMsgHelper<true,true>::AssertFailed( const char* pstrFile, unsigned int nLine, const char *pMsg )
{ __builtin_trap() /* STUB: not implemented */; }

void AssertMsgHelper<false,true>::AssertFailed( const char* pstrFile, unsigned int nLine, const char *pMsg )
{ __builtin_trap() /* STUB: not implemented */; }

void AssertMsgHelper<true,false>::AssertFailed( const char* pstrFile, unsigned int nLine, const char *pFmt, ... )
{ __builtin_trap() /* STUB: not implemented */; }

void AssertMsgHelper<false,false>::AssertFailed( const char* pstrFile, unsigned int nLine, const char *pFmt, ... )
{ __builtin_trap() /* STUB: not implemented */; }


