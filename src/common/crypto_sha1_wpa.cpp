#include "crypto.h"
#include <tier0/dbg.h>
#include <tier0/vprof.h>

#ifdef VALVE_CRYPTO_SHA1_WPA

extern "C" {
// external headers for sha1 and hmac-sha1 support
#include "../external/sha1-wpa/sha1.h"
}

//-----------------------------------------------------------------------------
// Purpose: Generate a keyed-hash MAC using SHA1
// Input:	pubData -			Plaintext data to digest
//			cubData -			length of data
//			pubKey -			key to use in HMAC
//			cubKey -			length of key
//			pOutDigest -		Pointer to receive hashed digest output
//-----------------------------------------------------------------------------
void CCrypto::GenerateHMAC( const uint8 *pubData, uint32 cubData, const uint8 *pubKey, uint32 cubKey, SHADigest_t *pOutputDigest )
{ __builtin_trap() /* STUB: not implemented */; }

// Standalone MD5 per RFC 1321.  What does thi shave to do with SHA1?
// Absolutely nothing, but the places where we need to use the reference
// implementation of SHA1 just so happen to be the same palces we need
// the reference implementation of MD5, so we are shoving this in here.
static void ComputeMD5( const void *pData, size_t cbData, uint8 pOut[16] )
{ __builtin_trap() /* STUB: not implemented */; }

void CCrypto::GenerateMD5Digest( const void *pData, size_t cbData, MD5Digest_t *pOutputDigest )
{ __builtin_trap() /* STUB: not implemented */; }

#endif // #ifdef VALVE_CRYPTO_SHA1_WPA
