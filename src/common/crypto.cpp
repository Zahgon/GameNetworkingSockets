//========= Copyright Valve LLC, All rights reserved. ========================

#include "crypto.h"

///////////////////////////////////////////////////////////////////////////////
//
// SipHash, used for challenge generation
//
// http://en.wikipedia.org/wiki/SipHash
//
// Code was copied from here:
// https://github.com/veorq/SipHash/blob/1b85a33b71f0fdd49942037a503b6798d67ef765/siphash24.c
//
///////////////////////////////////////////////////////////////////////////////

/* default: SipHash-2-4 */
#define cROUNDS 2
#define dROUNDS 4

#define ROTL(x,b) (uint64_t)( ((x) << (b)) | ( (x) >> (64 - (b))) )
#define U8TO64_LE(p) LittleQWord( *(const uint64*)(p) );

#define SIPROUND                                        \
  do {                                                  \
    v0 += v1; v1=ROTL(v1,13); v1 ^= v0; v0=ROTL(v0,32); \
    v2 += v3; v3=ROTL(v3,16); v3 ^= v2;                 \
    v0 += v3; v3=ROTL(v3,21); v3 ^= v0;                 \
    v2 += v1; v1=ROTL(v1,17); v1 ^= v2; v2=ROTL(v2,32); \
  } while(0)

uint64_t CCrypto::SipHash( const void *data, size_t inlen, const CCrypto::SipHashKey_t &k )
{ __builtin_trap() /* STUB: not implemented */; }

#ifdef DBGFLAG_VALIDATE
//-----------------------------------------------------------------------------
// Purpose: validates memory structures
//-----------------------------------------------------------------------------
void CCrypto::ValidateStatics( CValidator &validator, const char *pchName )
{ __builtin_trap() /* STUB: not implemented */; }
#endif // DBGFLAG_VALIDATE
