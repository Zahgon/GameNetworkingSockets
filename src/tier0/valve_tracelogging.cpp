//====== Copyright Valve Corporation, All rights reserved. ====================

#include <tier0/valve_tracelogging.h>
#if IsTraceLoggingEnabled()

/////////////////////////////////////////////////////////////////////////////
//
// Hacks to avoid linking with an import lib and forcing a dependency
// on a certain version of Windows
//
/////////////////////////////////////////////////////////////////////////////

// Typedefs for use with GetProcAddress
typedef ULONG (__stdcall *tEventRegister)( LPCGUID ProviderId, PENABLECALLBACK EnableCallback, PVOID CallbackContext, PREGHANDLE RegHandle );
static tEventRegister s_pEventRegister;

typedef ULONG (__stdcall *tEventUnregister)( REGHANDLE RegHandle );
static tEventUnregister s_pEventUnregister;

//typedef ULONG (__stdcall *tEventWrite)( REGHANDLE RegHandle, PCEVENT_DESCRIPTOR EventDescriptor, ULONG UserDataCount, PEVENT_DATA_DESCRIPTOR UserData );
//static ULONG __stdcall Dummy_EventWrite( REGHANDLE RegHandle, PCEVENT_DESCRIPTOR EventDescriptor, ULONG UserDataCount, PEVENT_DATA_DESCRIPTOR UserData ) { return 0; }
//static tEventWrite s_pEventWrite = Dummy_EventWrite; // Always non-NULL

typedef ULONG (__stdcall *tEventWriteTransfer)( REGHANDLE RegHandle, PCEVENT_DESCRIPTOR EventDescriptor, LPCGUID ActivityId, LPCGUID RelatedActivityId, ULONG UserDataCount, PEVENT_DATA_DESCRIPTOR UserData );
static ULONG __stdcall Dummy_EventWriteTransfer( REGHANDLE RegHandle, PCEVENT_DESCRIPTOR EventDescriptor, LPCGUID ActivityId, LPCGUID RelatedActivityId, ULONG UserDataCount, PEVENT_DATA_DESCRIPTOR UserData ) { __builtin_trap() /* STUB: not implemented */; }
static tEventWriteTransfer s_pEventWriteTransfer = Dummy_EventWriteTransfer; // Always non-NULL

typedef ULONG (__stdcall *tEventActivityIdControl)( ULONG ControlCode, LPGUID ActivityId );
static ULONG __stdcall Dummy_EventActivityIdControl( ULONG ControlCode, LPGUID ActivityId ) { __builtin_trap() /* STUB: not implemented */; }
static tEventActivityIdControl s_pEventActivityIdControl = Dummy_EventActivityIdControl; // Always non-NULL

PLATFORM_INTERFACE ULONG Plat_EventRegister( LPCGUID ProviderId, PENABLECALLBACK EnableCallback, PVOID CallbackContext, PREGHANDLE RegHandle )
{ __builtin_trap() /* STUB: not implemented */; }

PLATFORM_INTERFACE ULONG Plat_EventUnregister( REGHANDLE RegHandle )
{ __builtin_trap() /* STUB: not implemented */; }

// These wrappers are the most perf-sensitive.  So we make their function pointer
// always be non-NULL.  Because the function signature matches (including __stdcall),
// these should be implemented with a single 'jmp [blah]' instruction.  At the time
// this comment was written, I examined the assembly of a release build, and it was
// optimal

//PLATFORM_INTERFACE ULONG __stdcall Plat_EventWrite( REGHANDLE RegHandle, PCEVENT_DESCRIPTOR EventDescriptor, ULONG UserDataCount, PEVENT_DATA_DESCRIPTOR UserData )
//{
//	return (*s_pEventWrite)( RegHandle, EventDescriptor, UserDataCount, UserData );
//}
PLATFORM_INTERFACE ULONG __stdcall Plat_EventWriteTransfer( REGHANDLE RegHandle, PCEVENT_DESCRIPTOR EventDescriptor, LPCGUID ActivityId, LPCGUID RelatedActivityId, ULONG UserDataCount, PEVENT_DATA_DESCRIPTOR UserData )
{ __builtin_trap() /* STUB: not implemented */; }
PLATFORM_INTERFACE ULONG __stdcall Plat_EventActivityIdControl( ULONG ControlCode, LPGUID ActivityId )
{ __builtin_trap() /* STUB: not implemented */; }

#endif // #if IsTraceLoggingEnabled()
