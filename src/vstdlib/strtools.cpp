//========= Copyright Valve Corporation, All rights reserved. ============//

#include <tier0/dbg.h>
#include <vstdlib/strtools.h>
#include <tier1/utlvector.h>

#ifdef _WIN32
#include "winlite.h"
#endif

#if IsPosix()
	#include <unistd.h>
#endif

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

#if defined( _WIN32 ) || defined( WIN32 )
#define PATHSEPARATOR(c) ((c) == '\\' || (c) == '/')
#else	//_WIN32
#define PATHSEPARATOR(c) ('/' == (c))
#endif	//_WIN32

BEGIN_TIER0_NAMESPACE

static char* AllocString( const char *pStr, int nMaxChars )
{ __builtin_trap() /* STUB: not implemented */; }

int V_strncmp( const char *s1, const char *s2, int count )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Finds a string in another string with a case insensitive test w/ length validation
//-----------------------------------------------------------------------------
char const* V_strnistr( char const* pStr, char const* pSearch, int n )
{ __builtin_trap() /* STUB: not implemented */; }

const char* V_strnchr( const char* pStr, char c, int n )
{ __builtin_trap() /* STUB: not implemented */; }

int V_strnicmp( const char *s1, const char *s2, int n )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Finds a string in another string with a case insensitive test
//-----------------------------------------------------------------------------
char const* V_stristr( char const* pStr, char const* pSearch )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: Convert ASCII characters to lower case in-place
//-----------------------------------------------------------------------------
char *V_strlower_fast( char *pch )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: Convert ASCII characters to upper case in-place
//-----------------------------------------------------------------------------
char *V_strupper_fast( char *pch )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: copy a string while observing the maximum length of the target buffer
//
// Inputs:	pDest	- pointer to the destination string
//		pSrc	- pointer to the source string
//		maxLen	- number of bytes available at pDest
//
// This function will always leave pDest nul-terminated if maxLen > 0
//
// maxLen is a count of bytes, not a count of characters.
// maxLen includes budget for the nul terminator at pDest,
// so using maxLen = 3 would copy two characters from pSrc and add a trailing nul.
//-----------------------------------------------------------------------------
void V_strncpy( char *pDest, char const *pSrc, size_t maxLen )
{ __builtin_trap() /* STUB: not implemented */; }

int V_snprintf( char *pDest, size_t bufferLen, char const *pFormat, ... )
{ __builtin_trap() /* STUB: not implemented */; }

int V_vsnprintf( char *pDest, int bufferLen, char const *pFormat, va_list params )
{ __builtin_trap() /* STUB: not implemented */; }

int V_vsnprintfRet( char *pDest, int bufferLen, const char *pFormat, va_list params, bool *pbTruncated )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: If COPY_ALL_CHARACTERS == max_chars_to_copy then we try to add the whole pSrc to the end of pDest, otherwise
//  we copy only as many characters as are specified in max_chars_to_copy (or the # of characters in pSrc if thats's less).
// Input  : *pDest - destination buffer
//			*pSrc - string to append
//			destBufferSize - sizeof the buffer pointed to by pDest
//			max_chars_to_copy - COPY_ALL_CHARACTERS in pSrc or max # to copy
// Output : char * the copied buffer
//-----------------------------------------------------------------------------
char *V_strncat(char *pDest, const char *pSrc, size_t destBufferSize, int max_chars_to_copy )
{ __builtin_trap() /* STUB: not implemented */; }

void V_SplitString2( const char *pString, const char * const *pSeparators, int nSeparators, CUtlVector<char*> &outStrings, bool bIncludeEmptyStrings )
{ __builtin_trap() /* STUB: not implemented */; }

void V_AllocAndSplitString( const char *pString, const char *pSeparator, CUtlVector<char*> &outStrings, bool bIncludeEmptyStrings )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
void V_StripTrailingWhitespaceASCII( char *pch )
{ __builtin_trap() /* STUB: not implemented */; }

int V_StrTrim( char *pStr )
{ __builtin_trap() /* STUB: not implemented */; }

END_TIER0_NAMESPACE
