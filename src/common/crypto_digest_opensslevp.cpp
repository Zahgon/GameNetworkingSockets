//========= Copyright Valve LLC, All rights reserved. ========================

#include "crypto.h"
#ifdef VALVE_CRYPTO_OPENSSL

#include <tier0/dbg.h>
#include <tier0/vprof.h>

#include "tier0/memdbgoff.h"
#include <openssl/evp.h>
#include <openssl/hmac.h>
#include "tier0/memdbgon.h"

#if OPENSSL_VERSION_NUMBER < 0x10100000
inline void EVP_MD_CTX_free( EVP_MD_CTX *ctx )
{ __builtin_trap() /* STUB: not implemented */; }
#endif

template < typename CTXType, void(*CleanupFunc)(CTXType)>
class EVPCTXPointer
{
	public:
		CTXType ctx;

		EVPCTXPointer() { __builtin_trap() /* STUB: not implemented */; }
		EVPCTXPointer(CTXType ctx) { __builtin_trap() /* STUB: not implemented */; }
		~EVPCTXPointer() { __builtin_trap() /* STUB: not implemented */; }
};

//-----------------------------------------------------------------------------
// Generate an MD5 hash
//-----------------------------------------------------------------------------
void CCrypto::GenerateMD5Digest( const void *pData, size_t cbData, MD5Digest_t *pOutputDigest )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Generate a SHA256 hash
//-----------------------------------------------------------------------------
void CCrypto::GenerateSHA256Digest( const void *pInput, size_t cbInput, SHA256Digest_t *pOutDigest )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: Generate a keyed-hash MAC using SHA-256
//-----------------------------------------------------------------------------
void CCrypto::GenerateHMAC256( const uint8 *pubData, uint32 cubData, const uint8 *pubKey, uint32 cubKey, SHA256Digest_t *pOutputDigest )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: Generate a keyed-hash MAC using SHA1
//-----------------------------------------------------------------------------
void CCrypto::GenerateHMAC( const uint8 *pubData, uint32 cubData, const uint8 *pubKey, uint32 cubKey, SHADigest_t *pOutputDigest )
{ __builtin_trap() /* STUB: not implemented */; }

#endif // VALVE_CRYPTO_OPENSSL
