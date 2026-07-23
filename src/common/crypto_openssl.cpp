//========= Copyright Valve LLC, All rights reserved. ========================

#include "crypto.h"
#ifdef VALVE_CRYPTO_OPENSSL

#if defined(_WIN32)
#ifdef __MINGW32__
// x86intrin.h gets included by MinGW's winnt.h, so defining this avoids
// redefinition of AES-NI intrinsics below
#define _X86INTRIN_H_INCLUDED
#endif
#include "winlite.h"
#elif IsPosix()
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#endif

#include <tier0/vprof.h>
#include <tier1/utlmemory.h>

#include "opensslwrapper.h"

void OneTimeCryptoInitOpenSSL()
{ __builtin_trap() /* STUB: not implemented */; }

void CCrypto::Init()
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: Generates a cryptographiacally random block of data fit for any use.
// NOTE: Function terminates process on failure rather than returning false!
//-----------------------------------------------------------------------------
void CCrypto::GenerateRandomBlock( void *pvDest, int cubDest )
{ __builtin_trap() /* STUB: not implemented */; }

#endif // VALVE_CRYPTO_OPENSSL
