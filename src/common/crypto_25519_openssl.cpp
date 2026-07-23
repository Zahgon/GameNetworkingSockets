//========= Copyright Valve LLC, All rights reserved. ========================
#include "crypto.h"
#include "crypto_25519.h"
#include <tier0/dbg.h>

#ifdef VALVE_CRYPTO_25519_OPENSSLEVP

#include <openssl/evp.h>

#if OPENSSL_VERSION_NUMBER < 0x10101000
// https://www.openssl.org/docs/man1.1.1/man3/EVP_PKEY_get_raw_private_key.html
#error "Raw access to 25519 keys requires OpenSSL 1.1.1"
#endif

CEC25519KeyBase::~CEC25519KeyBase()
{ __builtin_trap() /* STUB: not implemented */; }

bool CEC25519KeyBase::IsValid() const
{ __builtin_trap() /* STUB: not implemented */; }

uint32 CEC25519KeyBase::GetRawData( void *pData ) const
{ __builtin_trap() /* STUB: not implemented */; }

void CEC25519KeyBase::Wipe()
{ __builtin_trap() /* STUB: not implemented */; }

bool CEC25519KeyBase::SetRawData( const void *pData, size_t cbData )
{ __builtin_trap() /* STUB: not implemented */; }

bool CCrypto::PerformKeyExchange( const CECKeyExchangePrivateKey &localPrivateKey, const CECKeyExchangePublicKey &remotePublicKey, SHA256Digest_t *pSharedSecretOut )
{ __builtin_trap() /* STUB: not implemented */; }


void CECSigningPrivateKey::GenerateSignature( const void *pData, size_t cbData, CryptoSignature_t *pSignatureOut ) const
{ __builtin_trap() /* STUB: not implemented */; }

bool CECSigningPublicKey::VerifySignature( const void *pData, size_t cbData, const CryptoSignature_t &signature ) const
{ __builtin_trap() /* STUB: not implemented */; }

bool CEC25519PrivateKeyBase::CachePublicKey()
{ __builtin_trap() /* STUB: not implemented */; }

#endif // #ifdef VALVE_CRYPTO_25519_OPENSSLEVP
