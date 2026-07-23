//========= Copyright Valve LLC, All rights reserved. ========================

#include "crypto.h"
#include "crypto_25519.h"
#include <tier0/dbg.h>

#ifdef VALVE_CRYPTO_25519_DONNA

#ifdef _WIN64
#include "intrin.h"
#endif

#ifdef _WIN32
#include "excpt.h"
#endif

extern "C" {
// external headers for curve25519 and ed25519 support, plus alternate 32-bit SSE2 versions
// (for x64, pure-C performance is on par with SSE2, so we don't compile the SSE2 versions)
#include "../external/ed25519-donna/ed25519.h"
#include "../external/curve25519-donna/curve25519.h"

#if defined( _M_IX86 ) || defined( __i386__ )
void curve25519_donna_sse2( curve25519_key mypublic, const curve25519_key secret, const curve25519_key basepoint );
void curve25519_donna_basepoint_sse2( curve25519_key mypublic, const curve25519_key secret );
void curved25519_scalarmult_basepoint_sse2( curved25519_key pk, const curved25519_key e );
void ed25519_publickey_sse2( const ed25519_secret_key sk, ed25519_public_key pk );
int ed25519_sign_open_sse2( const unsigned char *m, size_t mlen, const ed25519_public_key pk, const ed25519_signature RS );
void ed25519_sign_sse2( const unsigned char *m, size_t mlen, const ed25519_secret_key sk, const ed25519_public_key pk, ed25519_signature RS );

#ifdef OSX // We can assume SSE2 for all Intel macs running 32-bit code
#define CHOOSE_25519_IMPL( func ) func##_sse2
#else
static bool cpuid(uint32 function, uint32& out_eax, uint32& out_ebx, uint32& out_ecx, uint32& out_edx)
{ __builtin_trap() /* STUB: not implemented */; }

static bool CheckSSE2Technology()
{ __builtin_trap() /* STUB: not implemented */; }

#define CHOOSE_25519_IMPL( func ) ( CheckSSE2Technology() ? func##_sse2 : func )
#endif
#endif

#ifndef CHOOSE_25519_IMPL
#define CHOOSE_25519_IMPL( func ) func
#endif
}

//-----------------------------------------------------------------------------
// Purpose: Generate a shared secret from two exchanged curve25519 keys
//-----------------------------------------------------------------------------
bool CCrypto::PerformKeyExchange( const CECKeyExchangePrivateKey &localPrivateKey, const CECKeyExchangePublicKey &remotePublicKey, SHA256Digest_t *pSharedSecretOut )
{ __builtin_trap() /* STUB: not implemented */; }


void CECSigningPrivateKey::GenerateSignature( const void *pData, size_t cbData, CryptoSignature_t *pSignatureOut ) const
{ __builtin_trap() /* STUB: not implemented */; }


bool CECSigningPublicKey::VerifySignature( const void *pData, size_t cbData, const CryptoSignature_t &signature ) const
{ __builtin_trap() /* STUB: not implemented */; }

bool CEC25519KeyBase::SetRawData( const void *pData, size_t cbData )
{ __builtin_trap() /* STUB: not implemented */; }

CEC25519KeyBase::~CEC25519KeyBase()
{ __builtin_trap() /* STUB: not implemented */; }

void CEC25519KeyBase::Wipe()
{ __builtin_trap() /* STUB: not implemented */; }

bool CEC25519KeyBase::IsValid() const
{ __builtin_trap() /* STUB: not implemented */; }

uint32 CEC25519KeyBase::GetRawData( void *pData ) const
{ __builtin_trap() /* STUB: not implemented */; }

bool CEC25519PrivateKeyBase::CachePublicKey()
{ __builtin_trap() /* STUB: not implemented */; }

#endif // #ifdef VALVE_CRYPTO_25519_DONNA

