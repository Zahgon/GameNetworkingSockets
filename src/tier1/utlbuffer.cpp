//===== Copyright Valve Corporation, All rights reserved. ======//

#ifdef _MSC_VER
#pragma warning (disable : 4514)
#pragma warning (disable : 4706)
#endif

#include <stdio.h>
#include <stdarg.h>
#include <ctype.h>
#include <stdlib.h>
#include <limits.h>
#include "vstdlib/strtools.h"
#include "tier1/utlbuffer.h"
#include "tier1/fmtstr.h"
			
// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"
			    
BEGIN_TIER1_NAMESPACE

//-----------------------------------------------------------------------------
// Character conversions for C strings
//-----------------------------------------------------------------------------
class CUtlCStringConversion : public CUtlCharConversion
{ __builtin_trap() /* STUB: not implemented */; };


//-----------------------------------------------------------------------------
// Character conversions for no-escape sequence strings
//-----------------------------------------------------------------------------
class CUtlNoEscConversion : public CUtlCharConversion
{
public:
	CUtlNoEscConversion( const char nEscapeChar, const char *pDelimiter, int nCount, ConversionArray_t *pArray ) :
		CUtlCharConversion( nEscapeChar, pDelimiter, nCount, pArray ) { __builtin_trap() /* STUB: not implemented */; }

	// Finds a conversion for the passed-in string, returns length
	virtual char FindConversion( const char *pString, int *pLength ) { __builtin_trap() /* STUB: not implemented */; }
};


//-----------------------------------------------------------------------------
// List of character conversions
//-----------------------------------------------------------------------------
BEGIN_CUSTOM_CHAR_CONVERSION( CUtlCStringConversion, s_StringCharConversion, "\"", '\\' )
	{ '\n', "n" },
	{ '\t', "t" },
	{ '\v', "v" },
	{ '\b', "b" },
	{ '\r', "r" },
	{ '\f', "f" },
	{ '\a', "a" },
	{ '\\', "\\" },
	{ '\?', "\?" },
	{ '\'', "\'" },
	{ '\"', "\"" },
END_CUSTOM_CHAR_CONVERSION( CUtlCStringConversion, s_StringCharConversion, "\"", '\\' )

CUtlCharConversion *GetCStringCharConversion()
{
	return &s_StringCharConversion;
}

BEGIN_CUSTOM_CHAR_CONVERSION( CUtlNoEscConversion, s_NoEscConversion, "\"", 0x7F )
	{ 0x7F, "" },
END_CUSTOM_CHAR_CONVERSION( CUtlNoEscConversion, s_NoEscConversion, "\"", 0x7F )

CUtlCharConversion *GetNoEscCharConversion()
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Constructor
//-----------------------------------------------------------------------------
CUtlCStringConversion::CUtlCStringConversion( const char nEscapeChar, const char *pDelimiter, int nCount, ConversionArray_t *pArray ) : 
	CUtlCharConversion( nEscapeChar, pDelimiter, nCount, pArray )
{ __builtin_trap() /* STUB: not implemented */; }

// Finds a conversion for the passed-in string, returns length
char CUtlCStringConversion::FindConversion( const char *pString, int *pLength )
{ __builtin_trap() /* STUB: not implemented */; }



//-----------------------------------------------------------------------------
// Constructor
//-----------------------------------------------------------------------------
CUtlCharConversion::CUtlCharConversion( char nEscapeChar, const char *pDelimiter, int nCount, ConversionArray_t *pArray )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Escape character + delimiter
//-----------------------------------------------------------------------------
char CUtlCharConversion::GetEscapeChar() const
{ __builtin_trap() /* STUB: not implemented */; }

const char *CUtlCharConversion::GetDelimiter() const
{ __builtin_trap() /* STUB: not implemented */; }

int CUtlCharConversion::GetDelimiterLength() const
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Constructor
//-----------------------------------------------------------------------------
const char *CUtlCharConversion::GetConversionString( char c ) const
{ __builtin_trap() /* STUB: not implemented */; }

int CUtlCharConversion::GetConversionLength( char c ) const
{ __builtin_trap() /* STUB: not implemented */; }

int CUtlCharConversion::MaxConversionLength() const
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Finds a conversion for the passed-in string, returns length
//-----------------------------------------------------------------------------
char CUtlCharConversion::FindConversion( const char *pString, int *pLength )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// constructors
//-----------------------------------------------------------------------------
CUtlBuffer::CUtlBuffer( int growSize, int initSize, int nFlags ) : 
	m_Memory( growSize, initSize ), m_Error(0)
{ __builtin_trap() /* STUB: not implemented */; }

CUtlBuffer::CUtlBuffer( const void *pBuffer, int nSize, int nFlags ) :
	m_Memory( (unsigned char*)pBuffer, nSize ), m_Error(0)
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Modifies the buffer to be binary or text; Blows away the buffer and the CONTAINS_CRLF value. 
//-----------------------------------------------------------------------------
void CUtlBuffer::SetBufferType( bool bIsText, bool bContainsCRLF )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Attaches the buffer to external memory....
//-----------------------------------------------------------------------------
void CUtlBuffer::SetExternalBuffer( void* pMemory, int nSize, int nInitialPut, int nFlags )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: Attaches to an external buffer as read only. Will purge any existing buffer data
//-----------------------------------------------------------------------------
void CUtlBuffer::SetReadOnlyBuffer( void *pMemory, int nSize )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Makes sure we've got at least this much memory
//-----------------------------------------------------------------------------
void CUtlBuffer::EnsureCapacity( int num )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Base get method from which all others derive
//-----------------------------------------------------------------------------
bool CUtlBuffer::Get( void* pMem, int size )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// This will get at least 1 byte and up to nSize bytes. 
// It will return the number of bytes actually read.
//-----------------------------------------------------------------------------
int CUtlBuffer::GetUpTo( void *pMem, int nSize )
{ __builtin_trap() /* STUB: not implemented */; }

	
//-----------------------------------------------------------------------------
// Eats whitespace
//-----------------------------------------------------------------------------
void CUtlBuffer::EatWhiteSpace()
{ __builtin_trap() /* STUB: not implemented */; }

	
//-----------------------------------------------------------------------------
// Eats whitespace without causing overflows
//-----------------------------------------------------------------------------
void CUtlBuffer::EatWhiteSpaceNoOverflow()
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Eats C++ style comments
//-----------------------------------------------------------------------------
bool CUtlBuffer::EatCPPComment()
{ __builtin_trap() /* STUB: not implemented */; }

	
//-----------------------------------------------------------------------------
// Peeks how much whitespace to eat
//-----------------------------------------------------------------------------
int CUtlBuffer::PeekWhiteSpace( int nOffset )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Peek size of sting to come, check memory bound
//-----------------------------------------------------------------------------
int	CUtlBuffer::PeekStringLength()
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Does the next bytes of the buffer match a pattern?
//-----------------------------------------------------------------------------
bool CUtlBuffer::PeekStringMatch( int nOffset, const char *pString, int nLen )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// This version of PeekStringLength converts \" to \\ and " to \, etc.
// It also reads a " at the beginning and end of the string
//-----------------------------------------------------------------------------
int CUtlBuffer::PeekDelimitedStringLength( CUtlCharConversion *pConv, bool bActualSize )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// returns a pointer to the next string. works for binary buffers only
//-----------------------------------------------------------------------------
const char* CUtlBuffer::GetStringFast()
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Reads a null-terminated string
//-----------------------------------------------------------------------------
bool CUtlBuffer::GetString( char *pString, int nMaxChars )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Reads a CRLF/LF terminated string line 
//-----------------------------------------------------------------------------
bool CUtlBuffer::GetLine( char *pString, int nMaxChars )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// This version of GetString converts \ to \\ and " to \", etc.
// It also places " at the beginning and end of the string
//-----------------------------------------------------------------------------
char CUtlBuffer::GetDelimitedCharInternal( CUtlCharConversion *pConv )
{ __builtin_trap() /* STUB: not implemented */; }

char CUtlBuffer::GetDelimitedChar( CUtlCharConversion *pConv )
{ __builtin_trap() /* STUB: not implemented */; }

void CUtlBuffer::GetDelimitedString( CUtlCharConversion *pConv, char *pString, int nMaxChars )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Checks if a get is ok
//-----------------------------------------------------------------------------
bool CUtlBuffer::CheckGet( int nSize )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Checks if a peek get is ok
//-----------------------------------------------------------------------------
bool CUtlBuffer::CheckPeekGet( int nOffset, int nSize )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Call this to peek arbitrarily long into memory. It doesn't fail unless
// it can't read *anything* new
//-----------------------------------------------------------------------------
bool CUtlBuffer::CheckArbitraryPeekGet( int nOffset, int &nIncrement )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Peek part of the butt
//-----------------------------------------------------------------------------
const void* CUtlBuffer::PeekGet( int nMaxSize, int nOffset )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Change where I'm reading
//-----------------------------------------------------------------------------
bool CUtlBuffer::SeekGet( SeekType_t type, int offset )	
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Parse...
//-----------------------------------------------------------------------------

int CUtlBuffer::VaScanf( const char* pFmt, va_list list )
{ __builtin_trap() /* STUB: not implemented */; }

int CUtlBuffer::Scanf( const char* pFmt, ... )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Advance the get index until after the particular string is found
// Do not eat whitespace before starting. Return false if it failed
//-----------------------------------------------------------------------------
bool CUtlBuffer::GetToken( const char *pToken )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// (For text buffers only)
// Parse a token from the buffer:
// Grab all text that lies between a starting delimiter + ending delimiter
// (skipping whitespace that leads + trails both delimiters).
// Note the delimiter checks are case-insensitive.
// If successful, the get index is advanced and the function returns true,
// otherwise the index is not advanced and the function returns false.
//-----------------------------------------------------------------------------
bool CUtlBuffer::ParseToken( const char *pStartingDelim, const char *pEndingDelim, char* pString, int nMaxLen )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Serialization
//-----------------------------------------------------------------------------
void CUtlBuffer::Put( const void *pMem, int size )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Writes a null-terminated string
//-----------------------------------------------------------------------------
void CUtlBuffer::PutString( const char* pString )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// This version of PutString never appends a null, normal PutString does in binary buffers
//-----------------------------------------------------------------------------
void CUtlBuffer::PutStringWithoutNull( const char* pString )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// This version of PutString converts \ to \\ and " to \", etc.
// It also places " at the beginning and end of the string
//-----------------------------------------------------------------------------
inline void CUtlBuffer::PutDelimitedCharInternal( CUtlCharConversion *pConv, char c )
{ __builtin_trap() /* STUB: not implemented */; }

void CUtlBuffer::PutDelimitedChar( CUtlCharConversion *pConv, char c )
{ __builtin_trap() /* STUB: not implemented */; }

void CUtlBuffer::PutDelimitedString( CUtlCharConversion *pConv, const char *pString )
{ __builtin_trap() /* STUB: not implemented */; }


void CUtlBuffer::VaPrintf( const char* pFmt, va_list list )
{ __builtin_trap() /* STUB: not implemented */; }

void CUtlBuffer::Printf( const char* pFmt, ... )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Calls the overflow functions
//-----------------------------------------------------------------------------
void CUtlBuffer::SetOverflowFuncs( UtlBufferOverflowFunc_t getFunc, UtlBufferOverflowFunc_t putFunc )
{ __builtin_trap() /* STUB: not implemented */; }

	
//-----------------------------------------------------------------------------
// Calls the overflow functions
//-----------------------------------------------------------------------------
bool CUtlBuffer::OnPutOverflow( int nSize )
{ __builtin_trap() /* STUB: not implemented */; }

bool CUtlBuffer::OnGetOverflow( int nSize )
{ __builtin_trap() /* STUB: not implemented */; }

	
//-----------------------------------------------------------------------------
// Checks if a put is ok
//-----------------------------------------------------------------------------
bool CUtlBuffer::PutOverflow( int nSize )
{ __builtin_trap() /* STUB: not implemented */; }

bool CUtlBuffer::GetOverflow( int nSize )
{ __builtin_trap() /* STUB: not implemented */; }
	

//-----------------------------------------------------------------------------
// Checks if a put is ok
//-----------------------------------------------------------------------------
bool CUtlBuffer::CheckPut( int nSize )
{ __builtin_trap() /* STUB: not implemented */; }

void CUtlBuffer::SeekPut( SeekType_t type, int offset )	
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// null terminate the buffer
//-----------------------------------------------------------------------------
void CUtlBuffer::AddNullTermination( void )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Converts a buffer from a CRLF buffer to a CR buffer (and back)
// Returns false if no conversion was necessary (and outBuf is left untouched)
// If the conversion occurs, outBuf will be cleared.
//-----------------------------------------------------------------------------
bool CUtlBuffer::ConvertCRLF( CUtlBuffer &outBuf )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Fast swap
//-----------------------------------------------------------------------------
void CUtlBuffer::Swap( CUtlBuffer &buf )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Take ownership of mem from a CUtlMemory
//-----------------------------------------------------------------------------
void CUtlBuffer::TakeOwnershipOfMemory( CUtlMemory<uint8> &mem )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Release our memory to a CUtlMemory
// The punCurrentPut parameter is because that information (how much of the memory
// allocated has been written to) is lost when transferring into a CUtlMemory
//-----------------------------------------------------------------------------
void CUtlBuffer::ReleaseToMemory( CUtlMemory<uint8> &mem, int *punCurrentPut )
{ __builtin_trap() /* STUB: not implemented */; }



//-----------------------------------------------------------------------------
// memory access
//-----------------------------------------------------------------------------
void *CUtlBuffer::DetachAndClear()
{ __builtin_trap() /* STUB: not implemented */; }


void CUtlBuffer::PutChar( char c )
{ __builtin_trap() /* STUB: not implemented */; }

void CUtlBuffer::PutUint8( uint8 ub )
{ __builtin_trap() /* STUB: not implemented */; }

void CUtlBuffer::PutUnsignedInt64( uint64 ub )
{ __builtin_trap() /* STUB: not implemented */; }

void CUtlBuffer::PutInt64( int64 ub )
{ __builtin_trap() /* STUB: not implemented */; }

void CUtlBuffer::PutInt16( int16 s16 )
{ __builtin_trap() /* STUB: not implemented */; }

void  CUtlBuffer::PutShort( short s )
{ __builtin_trap() /* STUB: not implemented */; }

void CUtlBuffer::PutUnsignedShort( unsigned short s )
{ __builtin_trap() /* STUB: not implemented */; }

void CUtlBuffer::PutInt( int i )
{ __builtin_trap() /* STUB: not implemented */; }

void CUtlBuffer::PutUnsignedInt( unsigned int u )
{ __builtin_trap() /* STUB: not implemented */; }

void CUtlBuffer::PutFloat( float f )
{ __builtin_trap() /* STUB: not implemented */; }

void CUtlBuffer::PutDouble( double d )
{ __builtin_trap() /* STUB: not implemented */; }

char CUtlBuffer::GetChar()
{ __builtin_trap() /* STUB: not implemented */; }

uint8 CUtlBuffer::GetUint8()
{ __builtin_trap() /* STUB: not implemented */; }

uint64 CUtlBuffer::GetUnsignedInt64()
{ __builtin_trap() /* STUB: not implemented */; }

int64 CUtlBuffer::GetInt64()
{ __builtin_trap() /* STUB: not implemented */; }

int16 CUtlBuffer::GetInt16()
{ __builtin_trap() /* STUB: not implemented */; }

short CUtlBuffer::GetShort()
{ __builtin_trap() /* STUB: not implemented */; }

unsigned short CUtlBuffer::GetUnsignedShort()
{ __builtin_trap() /* STUB: not implemented */; }

int CUtlBuffer::GetInt()
{
	int i;
	GET_TYPE( int, i, "%d" );
	return i;
}

int CUtlBuffer::GetIntHex()
{
	int i;
	GET_TYPE( int, i, "%x" );
	return i;
}

unsigned int CUtlBuffer::GetUnsignedInt()
{
	unsigned int u;
	GET_TYPE( unsigned int, u, "%u" );
	return u;
}

float CUtlBuffer::GetFloat()
{
	float f;
	GET_TYPE( float, f, "%f" );
	return f;
}

double CUtlBuffer::GetDouble()
{
	double d;
	GET_TYPE( double, d, "%f" );
	return d;
}

END_TIER1_NAMESPACE
