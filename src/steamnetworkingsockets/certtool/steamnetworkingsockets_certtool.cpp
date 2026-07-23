//====== Copyright Valve Corporation, All rights reserved. ====================
//
// Steam datagram routing server
//
//=============================================================================

#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>

#include "../steamnetworkingsockets_internal.h"
#include "crypto.h"
#include "crypto_25519.h"
#include "keypair.h"
#include <vstdlib/random.h>
//#include "curl/curl.h"

// Include Steam datagram related stuff?
#ifdef STEAMNETWORKINGSOCKETS_ENABLE_SDR
	#define CERTTOOL_ENABLE_SDR
	#include <steamdatagram_tickets.h>
	#include "../sdr/steamdatagram_internal.h"
	#include <steamdatagram_gamecoordinator.h>
#endif

#include <vjson.h>

// Really?
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

// Must be the last include
#include <tier0/memdbgon.h>

using namespace SteamNetworkingSocketsLib;

///////////////////////////////////////////////////////////////////////////////
//
// Misc
//
///////////////////////////////////////////////////////////////////////////////

static void FatalError( const char *fmt, ... )
{ __builtin_trap() /* STUB: not implemented */; }

static void LoadFileIntoBuffer( const char *pszFilename, CUtlBuffer &buf )
{ __builtin_trap() /* STUB: not implemented */; }

///////////////////////////////////////////////////////////////////////////////
//
// Command line help and options
//
///////////////////////////////////////////////////////////////////////////////

const int k_nDefaultExpiryDays = 365*2;

CECSigningPrivateKey s_keyCAPriv;
CECSigningPublicKey s_keyCertPub;
std::vector<SteamNetworkingPOPID> s_vecPOPIDs;
std::vector<AppId_t> s_vecAppIDs;
int s_nExpiryDays = k_nDefaultExpiryDays;
bool s_bOutputJSON;
bool s_bOutputValveSrcds;
bool s_bOutputTrimWhitespace;
vjson::Object s_jsonOutput;

#ifdef CERTTOOL_ENABLE_SDR
	SteamDatagramRelayAuthTicket s_hostedServerTicketProperties;
#endif


static void PrintUsage()
{ __builtin_trap() /* STUB: not implemented */; }

void Printf( const char *pszFmt, ... )
{ __builtin_trap() /* STUB: not implemented */; }

static std::string KeyIDAsString( uint64 nKeyID )
{ __builtin_trap() /* STUB: not implemented */; }

static std::string PublicKeyAsAuthorizedKeys( const CECSigningPublicKey &pubKey )
{ __builtin_trap() /* STUB: not implemented */; }

static std::string PublicKeyAsAuthorizedKeys()
{ __builtin_trap() /* STUB: not implemented */; }

static std::string PublicKeyIDAsString()
{ __builtin_trap() /* STUB: not implemented */; }

static std::string CompressWhitespace( const char *s )
{ __builtin_trap() /* STUB: not implemented */; }

std::string Base64EncodeBuffer( const void *pBuf, size_t cbBuf, const char *pszNewline )
{ __builtin_trap() /* STUB: not implemented */; }

std::string Base64EncodeProtobuf( const google::protobuf::Message &msg, const char *pszNewline )
{ __builtin_trap() /* STUB: not implemented */; }

///////////////////////////////////////////////////////////////////////////////
//
// Cert creation
//
///////////////////////////////////////////////////////////////////////////////

static void AddPublicKeyInfoToJSON()
{ __builtin_trap() /* STUB: not implemented */; }

void GenKeyPair()
{ __builtin_trap() /* STUB: not implemented */; }

static const char k_szSDRCertPEMHeader[] = "-----BEGIN STEAMDATAGRAM CERT-----";
static const char k_szSDRCertPEMFooter[] = "-----END STEAMDATAGRAM CERT-----";

void PrintCertInfo( const CMsgSteamDatagramCertificateSigned &msgSigned, vjson::Object &outJSON )
{ __builtin_trap() /* STUB: not implemented */; }

std::string CertToPEM( const CMsgSteamDatagramCertificateSigned &msgCert )
{ __builtin_trap() /* STUB: not implemented */; }

void CreateCert()
{ __builtin_trap() /* STUB: not implemented */; }

template <typename TCryptoKey>
void PrintDHKey( const TCryptoKey &key, const char *pszPlainTextHeader, const char *pszJSON )
{ __builtin_trap() /* STUB: not implemented */; }

void GenDHKeyPair()
{ __builtin_trap() /* STUB: not implemented */; }

///////////////////////////////////////////////////////////////////////////////
//
// Hosted server ticket generation
//
///////////////////////////////////////////////////////////////////////////////

#ifdef CERTTOOL_ENABLE_SDR

void CreateHostedServerTicket()
{ __builtin_trap() /* STUB: not implemented */; }

#endif

///////////////////////////////////////////////////////////////////////////////
//
// main
//
///////////////////////////////////////////////////////////////////////////////

int main( int argc, char **argv )
{ __builtin_trap() /* STUB: not implemented */; }

#ifdef _WIN32
int APIENTRY WinMain( HINSTANCE hInstance,
	HINSTANCE hPrevInstance,
	LPSTR     lpCmdLine,
	int       nCmdShow )
{ __builtin_trap() /* STUB: not implemented */; }
#endif
