//====== Copyright Valve Corporation, All rights reserved. ====================

// Ug, I didn't know ostream used exceptions.  Isn't there a decent
// stream implementation that won't bring in 10000000000 dependencies?
#ifdef _MSC_VER
#pragma warning( disable: 4530 )
#endif

#include <time.h>
#include <ostream>
#include <memory>
#include <crypto.h>
#include <crypto_25519.h>
#include "steamnetworkingsockets_certstore.h"
#include <tier1/utlhashmap.h>

#ifdef DBGFLAG_VALIDATE
	#include <tier0/validator_std.h>
#endif

// Must be the last include
#include <tier0/memdbgon.h>

#define MsgOrOK( s ) ( (s).empty() ? "OK" : (s).c_str() )

namespace SteamNetworkingSocketsLib {

template <typename T, T kInvalidItem >
void CertAuthParameter<T,kInvalidItem>::SetIntersection( const CertAuthParameter<T,kInvalidItem> &a, const CertAuthParameter<T,kInvalidItem> &b )
{ __builtin_trap() /* STUB: not implemented */; }

template <typename T, T kInvalidItem >
void CertAuthParameter<T,kInvalidItem>::Setup( const T *pItems, int n )
{ __builtin_trap() /* STUB: not implemented */; }

template <typename T, T kInvalidItem >
void CertAuthParameter<T,kInvalidItem>::Print( std::ostream &out, void (*ItemPrint)( std::ostream &out, const T &x ) ) const
{ __builtin_trap() /* STUB: not implemented */; }

void CertAuthScope::Print( std::ostream &out, const char *pszIndent ) const
{ __builtin_trap() /* STUB: not implemented */; }

enum ETrust
{
	k_ETrust_Revoked = -3,
	k_ETrust_NotTrusted = -2,
	k_ETrust_UnknownWorking = -1,
	k_ETrust_Unknown = 0,
	k_ETrust_Trusted = 1,
	k_ETrust_Hardcoded = 2,
};

// List of certs presented for this public key.
// We only actually ever use one, and it's in the first slot.
// But on some occasions we may have more than one cert for
// a key (e.g. key rotation)
struct Cert
{
	ETrust m_eTrust = k_ETrust_Unknown;
	std::string m_status_msg; // If it's not trusted, why?
	std::string m_signed_data;
	uint64 m_ca_key_id = 0;
	std::string m_signature;
	CertAuthScope m_authScope;
	time_t m_timeCreated;

	bool Setup( const CMsgSteamDatagramCertificateSigned &msgCertSigned, CECSigningPublicKey &outPublicKey, SteamNetworkingErrMsg &errMsg )
	{ __builtin_trap() /* STUB: not implemented */; }

	void Print( std::ostream &out, const char *pszIndent ) const
	{ __builtin_trap() /* STUB: not implemented */; }

};

struct PublicKey
{
	ETrust m_eTrust = k_ETrust_Unknown;
	CECSigningPublicKey m_keyPublic;
	std::string m_status_msg; // If it's not trusted, why?
	std_vector<Cert> m_vecCerts;
	CertAuthScope m_effectiveAuthScope;
	int m_idxNewestValidCert = -1;

	uint64 CalculateKeyID() const { __builtin_trap() /* STUB: not implemented */; }

	inline bool IsTrusted() const
	{ __builtin_trap() /* STUB: not implemented */; }

	#ifdef STEAMNETWORKINGSOCKETS_HARDCODED_ROOT_CA_KEY
		void SlamHardcodedRootCA()
		{ __builtin_trap() /* STUB: not implemented */; }
	#endif

	#ifdef DBGFLAG_VALIDATE
		void Validate( CValidator &validator, const char *pchName ) const
		{ __builtin_trap() /* STUB: not implemented */; }
	#endif
};
static CUtlHashMap<uint64,std::unique_ptr<PublicKey>,std::equal_to<uint64>,std::hash<uint64> > s_mapPublicKeys;
static bool s_bTrustValid = false;

static PublicKey *FindPublicKey( uint64 nKeyID )
{ __builtin_trap() /* STUB: not implemented */; }

static void CertStore_OneTimeInit()
{ __builtin_trap() /* STUB: not implemented */; }

void CertStore_Reset()
{ __builtin_trap() /* STUB: not implemented */; }

void CertStore_AddKeyRevocation( uint64 key_id )
{ __builtin_trap() /* STUB: not implemented */; }

bool CertStore_AddCertFromBase64( const char *pszBase64, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

template< int kMaxSize = 1024  >
std::string V_sprintf_stdstring( const char *pszFmt, ... )
{ __builtin_trap() /* STUB: not implemented */; }

static void RecursiveEvaluateKeyTrust( PublicKey *pKey )
{ __builtin_trap() /* STUB: not implemented */; }

static void CertStore_EnsureTrustValid()
{ __builtin_trap() /* STUB: not implemented */; }

const CertAuthScope *CertStore_CheckCASignature( const std::string &signed_data, uint64 nCAKeyID, const std::string &signature, time_t timeNow, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

const CertAuthScope *CertStore_CheckCert( const CMsgSteamDatagramCertificateSigned &msgCertSigned, CMsgSteamDatagramCertificate &outMsgCert, time_t timeNow, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

const CertAuthScope *CertStore_CheckPublicKey( uint64 nKeyID, time_t timeNow, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

bool CheckCertAppID( const CMsgSteamDatagramCertificate &msgCert, const CertAuthScope *pCACertAuthScope, AppId_t nAppID, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

bool CheckCertPOPID( const CMsgSteamDatagramCertificate &msgCert, const CertAuthScope *pCACertAuthScope, SteamNetworkingPOPID popID, SteamNetworkingErrMsg &errMsg )
{ __builtin_trap() /* STUB: not implemented */; }

void CertStore_Check()
{ __builtin_trap() /* STUB: not implemented */; }

void CertStore_Print( std::ostream &out )
{ __builtin_trap() /* STUB: not implemented */; }

#ifdef DBGFLAG_VALIDATE
void CertStore_ValidateStatics( CValidator &validator )
{ __builtin_trap() /* STUB: not implemented */; }
#endif

} // namespace SteamNetworkingSocketsLib
