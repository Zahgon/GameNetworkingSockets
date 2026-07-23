#include "crypto.h"
#include "crypto_25519.h"

#include <tier0/dbg.h>

#ifdef VALVE_CRYPTO_25519_LIBSODIUM

#include <sodium/crypto_scalarmult_curve25519.h>
#include <sodium/crypto_sign_ed25519.h>
#include <sodium/utils.h>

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

#endif
