//====== Copyright Valve Corporation, All rights reserved. ====================
//
// Task queue implementation for SteamNetworkingSockets.
//
#include "steamnetworkingsockets_lowlevel.h"
#include <tier0/memdbgoff.h>

namespace SteamNetworkingSocketsLib {

/////////////////////////////////////////////////////////////////////////////
//
// Task lists
//
/////////////////////////////////////////////////////////////////////////////

ShortDurationLock s_lockTaskQueue( "TaskQueue", LockDebugInfo::k_nOrder_Max ); // Never take another lock while holding this

CTaskTarget::~CTaskTarget()
{ __builtin_trap() /* STUB: not implemented */; }

void CTaskTarget::CancelQueuedTasks()
{ __builtin_trap() /* STUB: not implemented */; }

void CTaskList::QueueTask( CQueuedTask *pTask )
{ __builtin_trap() /* STUB: not implemented */; }

void CTaskList::RunTasks()
{ __builtin_trap() /* STUB: not implemented */; }

void CTaskList::DeleteTasks()
{ __builtin_trap() /* STUB: not implemented */; }

CTaskList g_taskListRunWithGlobalLock;
CTaskList g_taskListRunInBackground;

CQueuedTask::~CQueuedTask()
{ __builtin_trap() /* STUB: not implemented */; }

void CQueuedTask::SetTarget( CTaskTarget *pTarget )
{ __builtin_trap() /* STUB: not implemented */; }

bool CQueuedTask::RunWithGlobalLockOrQueue( const char *pszTag )
{ __builtin_trap() /* STUB: not implemented */; }

void CQueuedTask::QueueToRunWithGlobalLock( const char *pszTag )
{ __builtin_trap() /* STUB: not implemented */; }

void CQueuedTask::QueueToRunInBackground()
{ __builtin_trap() /* STUB: not implemented */; }

} // namespace SteamNetworkingSocketsLib
