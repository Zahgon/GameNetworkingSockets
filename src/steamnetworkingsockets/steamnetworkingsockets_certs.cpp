//====== Copyright Valve Corporation, All rights reserved. ====================

#include <crypto.h>
#include <crypto_25519.h>
#include "steamnetworkingsockets_internal.h"

// Must be the last include
#include <tier0/memdbgon.h>

namespace SteamNetworkingSocketsLib {

uint64 CalculatePublicKeyID_Ed25519( const void *pPubKey, size_t cbPubKey )
{ __builtin_trap() /* STUB: not implemented */; }

uint64 CalculatePublicKeyID( const CECSigningPublicKey &pubKey )
{ __builtin_trap() /* STUB: not implemented */; }

// Returns:
// -1  Bogus data
// 0   Unknown type
// 1   OK
static int SteamNetworkingIdentityFromLegacyBinaryProtobufMsg( SteamNetworkingIdentity &identity, const CMsgSteamNetworkingIdentityLegacyBinary &msgIdentity, SteamDatagramErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

bool BSteamNetworkingIdentityFromLegacyBinaryProtobuf( SteamNetworkingIdentity &identity, const CMsgSteamNetworkingIdentityLegacyBinary &msgIdentity, SteamDatagramErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

bool BSteamNetworkingIdentityFromLegacySteamID( SteamNetworkingIdentity &identity, uint64 legacy_steam_id, SteamDatagramErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }


bool BSteamNetworkingIdentityFromLegacyBinaryProtobuf( SteamNetworkingIdentity &identity, const std::string &bytesMsgIdentity, SteamDatagramErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

int SteamNetworkingIdentityFromSignedCert( SteamNetworkingIdentity &result, const CMsgSteamDatagramCertificateSigned &msgCertSigned, SteamDatagramErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

bool BSteamNetworkingIdentityToProtobufInternal( const SteamNetworkingIdentity &identity, std::string *strIdentity, CMsgSteamNetworkingIdentityLegacyBinary *msgIdentityLegacyBinary, SteamDatagramErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

bool BSteamNetworkingIdentityToProtobufInternal( const SteamNetworkingIdentity &identity, std::string *strIdentity, std::string *bytesMsgIdentityLegacyBinary, SteamDatagramErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

/// Check an arbitrary signature against a public key.
bool BCheckSignature( const std::string &signed_data, CMsgSteamDatagramCertificate_EKeyType eKeyType, const std::string &public_key, const std::string &signature, SteamDatagramErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

bool ParseCertFromBase64( const char *pBase64Data, size_t cbBase64Data, CMsgSteamDatagramCertificateSigned &outMsgSignedCert, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

bool ParseCertFromPEM( const void *pCert, size_t cbCert, CMsgSteamDatagramCertificateSigned &outMsgSignedCert, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

}
