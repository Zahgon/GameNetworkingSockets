//========= Copyright Valve LLC, All rights reserved. ========================

// Note: not using precompiled headers! This file is included directly by
// several different projects and may include Crypto++ headers depending
// on compile-time defines, which in turn pulls in other odd dependencies

#include "keypair.h"
#include "crypto.h"
#include "crypto_25519.h"
#include <tier1/utlbuffer.h>

static const char k_szOpenSSHPrivatKeyPEMHeader[] = "-----BEGIN OPENSSH PRIVATE KEY-----";
static const char k_szOpenSSHPrivatKeyPEMFooter[] = "-----END OPENSSH PRIVATE KEY-----";

static bool BCheckAndEatBytes( CUtlBuffer &buf, const void *data, int sz )
{ __builtin_trap() /* STUB: not implemented */; }

static bool BOpenSSHGetUInt32( CUtlBuffer &buf, uint32 &result )
{ __builtin_trap() /* STUB: not implemented */; }

static void OpenSSHWriteUInt32( CUtlBuffer &buf, uint32 data )
{ __builtin_trap() /* STUB: not implemented */; }

static const uint32 k_nBinarySSHEd25519KeyTypeIDLen = 15;

static bool BOpenSSHBinaryEd25519CheckAndEatKeyType( CUtlBuffer &buf )
{ __builtin_trap() /* STUB: not implemented */; }

static void OpenSSHBinaryEd25519WriteKeyType( CUtlBuffer &buf )
{ __builtin_trap() /* STUB: not implemented */; }

static bool BOpenSSHBinaryReadFixedSizeKey( CUtlBuffer &buf, void *pOut, uint32 cbExpectedSize )
{ __builtin_trap() /* STUB: not implemented */; }

static void OpenSSHBinaryWriteFixedSizeKey( CUtlBuffer &buf, const void *pData, uint32 cbSize )
{ __builtin_trap() /* STUB: not implemented */; }

static bool BParseOpenSSHBinaryEd25519Private( CUtlBuffer &buf, uint8 *pPrivateThenPublicKey )
{ __builtin_trap() /* STUB: not implemented */; }

static int OpenSSHBinaryBeginSubBlock( CUtlBuffer &buf )
{ __builtin_trap() /* STUB: not implemented */; }

static void OpenSSHBinaryEndSubBlock( CUtlBuffer &buf, int nSaveTell )
{ __builtin_trap() /* STUB: not implemented */; }

static void OpenSSHBinaryWriteEd25519Private( CUtlBuffer &buf, const uint8 *pPrivKey, const uint8 *pPubKey )
{ __builtin_trap() /* STUB: not implemented */; }

static bool BParseOpenSSHBinaryEd25519Public( CUtlBuffer &buf, uint8 *pKey )
{ __builtin_trap() /* STUB: not implemented */; }

static void OpenSSHBinaryEd25519WritePublic( CUtlBuffer &buf, const uint8 *pKey )
{ __builtin_trap() /* STUB: not implemented */; }

static bool GetBinaryDataAsPEM( char *pchPEMData, uint32_t cubPEMData, uint32_t *pcubPEMData, const void *pBinaryData, uint32 cbBinaryData, const char *pchPrefix, const char *pchSuffix )
{ __builtin_trap() /* STUB: not implemented */; }

CCryptoKeyBase::~CCryptoKeyBase() { __builtin_trap() /* STUB: not implemented */; }

bool CCryptoKeyBase::GetRawDataAsStdString( std::string *pString ) const
{ __builtin_trap() /* STUB: not implemented */; }

bool CCryptoKeyBase::SetRawDataAndWipeInput( void *pData, size_t cbData )
{ __builtin_trap() /* STUB: not implemented */; }

bool CCryptoKeyBase::SetRawDataWithoutWipingInput( const void *pData, size_t cbData )
{ __builtin_trap() /* STUB: not implemented */; }

bool CCryptoKeyBase::SetFromHexEncodedString( const char *pchEncodedKey )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: Initialize a key object from a base-64 encoded string of the raw key bytes
// Input:	pchEncodedKey -		Pointer to the base-64 encoded key string
// Output:  true if successful, false if initialization failed
//-----------------------------------------------------------------------------
bool CCryptoKeyBase::SetFromBase64EncodedString( const char *pchEncodedKey )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: Compare two keys for equality
// Output:  true if the keys are identical
//-----------------------------------------------------------------------------
bool CCryptoKeyBase::operator==( const CCryptoKeyBase &rhs ) const
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: Return true if our raw data matches the the specified buffer
//-----------------------------------------------------------------------------
bool CCryptoKeyBase::BMatchesRawData( const void *pData, size_t cbData ) const
{ __builtin_trap() /* STUB: not implemented */; }

void CCryptoKeyBase::CopyFrom( const CCryptoKeyBase &x )
{ __builtin_trap() /* STUB: not implemented */; }

bool CCryptoKeyBase::LoadFromAndWipeBuffer( void *pBuffer, size_t cBytes )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// CCryptoKeyBase_RawBuffer
//-----------------------------------------------------------------------------

CCryptoKeyBase_RawBuffer::~CCryptoKeyBase_RawBuffer()
{ __builtin_trap() /* STUB: not implemented */; }

bool CCryptoKeyBase_RawBuffer::IsValid() const
{ __builtin_trap() /* STUB: not implemented */; }

uint32 CCryptoKeyBase_RawBuffer::GetRawData( void *pData ) const
{ __builtin_trap() /* STUB: not implemented */; }

bool CCryptoKeyBase_RawBuffer::SetRawData( const void *pData, size_t cbData )
{ __builtin_trap() /* STUB: not implemented */; }

bool CCryptoKeyBase_RawBuffer::InternalSetRawDataBuffer( const void *pData, size_t cbData )
{ __builtin_trap() /* STUB: not implemented */; }

void CCryptoKeyBase_RawBuffer::Wipe()
{ __builtin_trap() /* STUB: not implemented */; }

void CCryptoKeyBase_RawBuffer::InternalWipeRawDataBuffer()
{ __builtin_trap() /* STUB: not implemented */; }

bool CCryptoKeyBase_RawBuffer::EnsureRawDataPtrAvailable()
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// CEC25519PrivateKeyBase
//-----------------------------------------------------------------------------

CEC25519PrivateKeyBase::~CEC25519PrivateKeyBase()
{ __builtin_trap() /* STUB: not implemented */; }

void CEC25519PrivateKeyBase::Wipe()
{ __builtin_trap() /* STUB: not implemented */; }

bool CEC25519PrivateKeyBase::GetPublicKey( CEC25519PublicKeyBase *pPublicKey ) const
{ __builtin_trap() /* STUB: not implemented */; }

bool CEC25519PrivateKeyBase::MatchesPublicKey( const CEC25519PublicKeyBase &publicKey ) const
{ __builtin_trap() /* STUB: not implemented */; }

bool CEC25519PrivateKeyBase::SetRawData( const void *pData, size_t cbData )
{ __builtin_trap() /* STUB: not implemented */; }

CEC25519PublicKeyBase::~CEC25519PublicKeyBase() { __builtin_trap() /* STUB: not implemented */; }
CECKeyExchangePrivateKey::~CECKeyExchangePrivateKey() { __builtin_trap() /* STUB: not implemented */; }
CECKeyExchangePublicKey::~CECKeyExchangePublicKey() { __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// CECSigningPrivateKey
//-----------------------------------------------------------------------------

bool CECSigningPrivateKey::GetAsPEM( char *pchPEMData, uint32_t cubPEMData, uint32_t *pcubPEMData ) const
{ __builtin_trap() /* STUB: not implemented */; }

bool CECSigningPrivateKey::LoadFromAndWipeBuffer( void *pBuffer, size_t cBytes )
{ __builtin_trap() /* STUB: not implemented */; }

bool CECSigningPrivateKey::ParsePEM( const char *pBuffer, size_t cBytes )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// CECSigningPublicKey
//-----------------------------------------------------------------------------

bool CECSigningPublicKey::GetAsOpenSSHAuthorizedKeys( char *pchData, uint32 cubData, uint32 *pcubData, const char *pszComment ) const
{ __builtin_trap() /* STUB: not implemented */; }

bool CECSigningPublicKey::LoadFromAndWipeBuffer( void *pBuffer, size_t cBytes )
{ __builtin_trap() /* STUB: not implemented */; }

bool CECSigningPublicKey::SetFromOpenSSHAuthorizedKeys( const char *pchData, size_t cbData )
{ __builtin_trap() /* STUB: not implemented */; }

void CCrypto::GenerateKeyExchangeKeyPair( CECKeyExchangePublicKey *pPublicKey, CECKeyExchangePrivateKey *pPrivateKey )
{ __builtin_trap() /* STUB: not implemented */; }

void CCrypto::GenerateSigningKeyPair( CECSigningPublicKey *pPublicKey, CECSigningPrivateKey *pPrivateKey )
{ __builtin_trap() /* STUB: not implemented */; }
