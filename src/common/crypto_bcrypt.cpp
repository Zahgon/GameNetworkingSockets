//========= Copyright Valve LLC, All rights reserved. ========================
#include "crypto.h"

#ifdef VALVE_CRYPTO_BCRYPT

#include <tier0/vprof.h>
#include <tier1/utlmemory.h>

#include <windows.h>
#include <stdio.h>
#include <bcrypt.h>
#pragma comment(lib, "Bcrypt.lib")

#ifndef NT_SUCCESS
#define NT_SUCCESS(Status) ((NTSTATUS)(Status) >= 0)
#endif

#ifndef NT_ERROR
#define NT_ERROR(Status) ((ULONG)(Status) >> 30 == 3)
#endif

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

static BCRYPT_ALG_HANDLE hAlgRandom = INVALID_HANDLE_VALUE;
static BCRYPT_ALG_HANDLE hAlgSHA256 = INVALID_HANDLE_VALUE;
static BCRYPT_ALG_HANDLE hAlgHMACSHA256 = INVALID_HANDLE_VALUE;
static BCRYPT_ALG_HANDLE hAlgHMACSHA1 = INVALID_HANDLE_VALUE;
static BCRYPT_ALG_HANDLE hAlgMD5 = INVALID_HANDLE_VALUE;
static ULONG cbBufferSHA256 = 0;
static ULONG cbBufferHMACSHA256 = 0;
static ULONG cbBufferHMACSHA1 = 0;
static ULONG cbBufferMD5 = 0;

typedef struct _BCryptContext {
	BCRYPT_ALG_HANDLE hAlgAES;
	HANDLE hKey;
	PUCHAR pbKeyObject;
	ULONG cbKeyObject;

	_BCryptContext() { __builtin_trap() /* STUB: not implemented */; }

	~_BCryptContext() { __builtin_trap() /* STUB: not implemented */; }
} BCryptContext;

void CCrypto::Init()
{ __builtin_trap() /* STUB: not implemented */; }

SymmetricCryptContextBase::SymmetricCryptContextBase()
{ __builtin_trap() /* STUB: not implemented */; }

void SymmetricCryptContextBase::Wipe()
{ __builtin_trap() /* STUB: not implemented */; }

bool AES_GCM_CipherContext::InitCipher( const void *pKey, size_t cbKey, size_t cbIV, size_t cbTag, bool bEncrypt )
{ __builtin_trap() /* STUB: not implemented */; }

bool AES_GCM_EncryptContext::Encrypt(
		const void *pPlaintextData, size_t cbPlaintextData,
		const void *pIV,
		void *pEncryptedDataAndTag, uint32 *pcbEncryptedDataAndTag,
		const void *pAdditionalAuthenticationData, size_t cbAuthenticationData // Optional additional authentication data.  Not encrypted, but will be included in the tag, so it can be authenticated.
		)
{ __builtin_trap() /* STUB: not implemented */; }

bool AES_GCM_DecryptContext::Decrypt(
		const void *pEncryptedDataAndTag, size_t cbEncryptedDataAndTag,
		const void *pIV,
		void *pPlaintextData, uint32 *pcbPlaintextData,
		const void *pAdditionalAuthenticationData, size_t cbAuthenticationData
		)
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: Generate a SHA256 hash
// Input:	pchInput -			Plaintext string of item to hash (null terminated)
//			pOutDigest -		Pointer to receive hashed digest output
//-----------------------------------------------------------------------------
void CCrypto::GenerateSHA256Digest( const void *pInput, size_t cbInput, SHA256Digest_t *pOutDigest )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: Generates a cryptographiacally random block of data fit for any use.
// NOTE: Function terminates process on failure rather than returning false!
//-----------------------------------------------------------------------------
void CCrypto::GenerateRandomBlock( void *pvDest, int cubDest )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: Generate a keyed-hash MAC using SHA-256
//-----------------------------------------------------------------------------
void CCrypto::GenerateHMAC256( const uint8 *pubData, uint32 cubData, const uint8 *pubKey, uint32 cubKey, SHA256Digest_t *pOutputDigest )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: Generate an MD5 hash (used only for TURN long-term credential key derivation)
//-----------------------------------------------------------------------------
void CCrypto::GenerateMD5Digest( const void *pData, size_t cbData, MD5Digest_t *pOutputDigest )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: Generate a keyed-hash MAC using SHA1
//-----------------------------------------------------------------------------
void CCrypto::GenerateHMAC( const uint8 *pubData, uint32 cubData, const uint8 *pubKey, uint32 cubKey, SHADigest_t *pOutputDigest )
{ __builtin_trap() /* STUB: not implemented */; }

#endif // VALVE_CRYPTO_BCRYPT
