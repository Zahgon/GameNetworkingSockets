//====== Copyright Valve Corporation, All rights reserved. ====================

#include <atomic>
#include <tier1/utlbuffer.h>
#include "steamnetworkingsockets_internal.h"
#include "../tier1/ipv6text.h"

// Must be the last include
#include <tier0/memdbgon.h>

namespace SteamNetworkingSocketsLib
{


std::string Indent( const char *s )
{ __builtin_trap() /* STUB: not implemented */; }

const char *GetAvailabilityString( ESteamNetworkingAvailability a )
{ __builtin_trap() /* STUB: not implemented */; }

uint32 Murmorhash32( const void *data, size_t len )
{ __builtin_trap() /* STUB: not implemented */; }

} // namespace SteamNetworkingSocketsLib
using namespace SteamNetworkingSocketsLib;

///////////////////////////////////////////////////////////////////////////////
//
// SteamNetworkingIdentity helpers
//
///////////////////////////////////////////////////////////////////////////////

STEAMNETWORKINGSOCKETS_INTERFACE void SteamNetworkingIPAddr_ToString( const SteamNetworkingIPAddr *pAddr, char *buf, size_t cbBuf, bool bWithPort )
{ __builtin_trap() /* STUB: not implemented */; }

STEAMNETWORKINGSOCKETS_INTERFACE bool SteamNetworkingIPAddr_ParseString( SteamNetworkingIPAddr *pAddr, const char *pszStr )
{ __builtin_trap() /* STUB: not implemented */; }

STEAMNETWORKINGSOCKETS_INTERFACE ESteamNetworkingFakeIPType SteamNetworkingIPAddr_GetFakeIPType( const SteamNetworkingIPAddr *pAddr )
{ __builtin_trap() /* STUB: not implemented */; }

STEAMNETWORKINGSOCKETS_INTERFACE void SteamNetworkingIdentity_ToString( const SteamNetworkingIdentity *pIdentity, char *buf, size_t cbBuf )
{ __builtin_trap() /* STUB: not implemented */; }

STEAMNETWORKINGSOCKETS_INTERFACE bool SteamNetworkingIdentity_ParseString( SteamNetworkingIdentity *pIdentity, size_t sizeofIdentity, const char *pszStr )
{ __builtin_trap() /* STUB: not implemented */; }
