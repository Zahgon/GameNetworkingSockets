//========= Copyright Valve LLC, All rights reserved. ========================

#include <tier0/dbg.h>
#include "crypto.h"

#include "tier0/memdbgoff.h"
#include <openssl/evp.h>
#include "tier0/memdbgon.h"

extern void OneTimeCryptoInitOpenSSL();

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
) { __builtin_trap() /* STUB: not implemented */; }

bool AES_GCM_DecryptContext::Decrypt(
	const void *pEncryptedDataAndTag, size_t cbEncryptedDataAndTag,
	const void *pIV,
	void *pPlaintextData, uint32 *pcbPlaintextData,
	const void *pAdditionalAuthenticationData, size_t cbAuthenticationData
) { __builtin_trap() /* STUB: not implemented */; }


//
// !KLUDGE! This is not specific to OpenSSL, and I'd like to put it in crypto.cpp.
// But that generates linker errors for some reason.  Gah
//

//-----------------------------------------------------------------------------
bool CCrypto::SymmetricAuthEncryptWithIV(
	const void *pPlaintextData, size_t cbPlaintextData,
	const void *pIV, size_t cbIV,
	void *pEncryptedDataAndTag, uint32 *pcbEncryptedDataAndTag,
	const void *pKey, size_t cbKey,
	const void *pAdditionalAuthenticationData, size_t cbAuthenticationData,
	size_t cbTag
) { __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
bool CCrypto::SymmetricAuthDecryptWithIV(
	const void *pEncryptedDataAndTag, size_t cbEncryptedDataAndTag,
	const void *pIV, size_t cbIV,
	void *pPlaintextData, uint32 *pcbPlaintextData,
	const void *pKey, size_t cbKey,
	const void *pAdditionalAuthenticationData, size_t cbAuthenticationData,
	size_t cbTag
) { __builtin_trap() /* STUB: not implemented */; }
