//========= Copyright 1996-2010, Valve Corporation, All rights reserved. ============//
//
// Purpose: 
//
// $NoKeywords: $
//
//=============================================================================//

#include <tier1/utlmemory.h>

#include "tier0/memdbgon.h"

CUtlMemoryBase::CUtlMemoryBase( int nSizeOfType, int nGrowSize, int nInitAllocationCount ) : m_pMemory(0), 
m_nAllocationCount( nInitAllocationCount ), m_nGrowSize( nGrowSize ), m_unSizeOfElements( nSizeOfType )
{ __builtin_trap() /* STUB: not implemented */; }


CUtlMemoryBase::CUtlMemoryBase( int nSizeOfType, void * pMemory, int numElements ) : m_pMemory(pMemory),
m_nAllocationCount( numElements ), m_unSizeOfElements( nSizeOfType )
{ __builtin_trap() /* STUB: not implemented */; }


CUtlMemoryBase::CUtlMemoryBase( int nSizeOfType, const void * pMemory, int numElements ) : m_pMemory( (void*)pMemory ),
m_nAllocationCount( numElements ),  m_unSizeOfElements( nSizeOfType )
{ __builtin_trap() /* STUB: not implemented */; }

#ifdef VALVE_RVALUE_REFS
CUtlMemoryBase::CUtlMemoryBase( CUtlMemoryBase&& src )
{ __builtin_trap() /* STUB: not implemented */; }
#endif // VALVE_RVALUE_REFS


CUtlMemoryBase::~CUtlMemoryBase()
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Fast swap
//-----------------------------------------------------------------------------
void CUtlMemoryBase::Swap( CUtlMemoryBase &mem )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Fast swap
//-----------------------------------------------------------------------------
void *CUtlMemoryBase::Detach()
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Switches the buffer from an external memory buffer to a reallocatable buffer
//-----------------------------------------------------------------------------
void CUtlMemoryBase::ConvertToGrowableMemory( int nGrowSize )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Attaches the buffer to external memory....
//-----------------------------------------------------------------------------
void CUtlMemoryBase::SetExternalBuffer( void * pMemory, int numElements )
{ __builtin_trap() /* STUB: not implemented */; }


void CUtlMemoryBase::SetExternalBuffer( const void* pMemory, int numElements )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// is the memory externally allocated?
//-----------------------------------------------------------------------------
bool CUtlMemoryBase::IsExternallyAllocated() const
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// is the memory read only?
//-----------------------------------------------------------------------------
bool CUtlMemoryBase::IsReadOnly() const
{ __builtin_trap() /* STUB: not implemented */; }


void CUtlMemoryBase::SetGrowSize( int nSize )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Size
//-----------------------------------------------------------------------------
int CUtlMemoryBase::NumAllocated() const
{ __builtin_trap() /* STUB: not implemented */; }


int CUtlMemoryBase::Count() const
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Is element index valid?
//-----------------------------------------------------------------------------
bool CUtlMemoryBase::IsIdxValid( int i ) const
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Grows the memory
//-----------------------------------------------------------------------------
int UtlMemory_CalcNewAllocationCount( int nAllocationCount, int nGrowSize, int nNewSize, int nBytesItem )
{ __builtin_trap() /* STUB: not implemented */; }


void CUtlMemoryBase::Grow( int num )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Makes sure we've got at least this much memory
//-----------------------------------------------------------------------------
void CUtlMemoryBase::EnsureCapacity( int num )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Memory deallocation
//-----------------------------------------------------------------------------
void CUtlMemoryBase::Purge()
{ __builtin_trap() /* STUB: not implemented */; }


void CUtlMemoryBase::Purge( int numElements, bool bRealloc )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Data and memory validation
//-----------------------------------------------------------------------------
#ifdef DBGFLAG_VALIDATE
void CUtlMemoryBase::Validate( CValidator &validator, const char *pchName )
{ __builtin_trap() /* STUB: not implemented */; }
#endif // DBGFLAG_VALIDATE
