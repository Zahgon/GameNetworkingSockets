//========= Copyright Valve Corporation, All rights reserved. =================//

#include <functional>

#include <tier1/netadr.h>
#include <tier0/platform_sockets.h>

#include <vstdlib/strtools.h>
#include "ipv6text.h"

const byte k_ipv6Bytes_LinkLocalAllNodes[16] = { 0xff, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01 }; // ff02:1
const byte k_ipv6Bytes_Loopback[16]          = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01 }; // ::1
const byte k_ipv6Bytes_Any[16]               = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }; // ::0


//---------------------------------------------------------------------------------
//
// CIPAddress
//
//---------------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Purpose: Convert the given IP address to a string representation.
//			Optionally will include the given port if punPort is not null.
//-----------------------------------------------------------------------------
void CIPAddress::ToString( char *pchBuffer, uint32 unBufferSize, const uint16 *punPort ) const
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: Is this IP part of one of the reserved blocks?
//-----------------------------------------------------------------------------
bool CIPAddress::IsReservedAdr () const
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: Does this object have an IP value set
//-----------------------------------------------------------------------------
bool CIPAddress::HasIP() const
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: Compare this IP address with another for equality
//-----------------------------------------------------------------------------
bool CIPAddress::operator==(const CIPAddress &a) const
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: Inequality comparison
//-----------------------------------------------------------------------------
bool CIPAddress::operator!=(const CIPAddress &netadr) const
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: For sorting lists/trees of IP addresses
//-----------------------------------------------------------------------------
bool CIPAddress::operator<(const CIPAddress &netadr) const
{ __builtin_trap() /* STUB: not implemented */; }

unsigned int CIPAddress::GetHashKey( const CIPAddress &netadr )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: Legacy - just returns HasIP()
//-----------------------------------------------------------------------------
bool CIPAddress::IsValid() const
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: Is this IP address a "loopback" special address, such as 127.0.0.1?
//-----------------------------------------------------------------------------
bool CIPAddress::IsLoopback() const
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: Is this IP address a broadcast address?
//-----------------------------------------------------------------------------
bool CIPAddress::IsBroadcast() const
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: Get the ipv6 bytes (network byte order) of this address. Works even
//			if this is an m_IPv4Bytes address, it will return a "mapped" ipv6 address.
//-----------------------------------------------------------------------------
void CIPAddress::GetIPV6( byte *result ) const
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: Is this an ipv6 address that is actually a mapped m_IPv4Bytes address
//-----------------------------------------------------------------------------
bool CIPAddress::IsMappedIPv4() const
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: For an "m_IPv4Bytes address mapped into ipv6 space", this will internally 
//			convert it to a plain m_IPv4Bytes address.
//-----------------------------------------------------------------------------
bool CIPAddress::BConvertMappedToIPv4()
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: For an m_IPv4Bytes address, this will internally convert it into a mapped
//			address in ipv6 space.
//-----------------------------------------------------------------------------
bool CIPAddress::BConvertIPv4ToMapped()
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: Initialize the object from a sockaddr structure. May be m_IPv4Bytes or ipv6.
//-----------------------------------------------------------------------------
bool CIPAddress::SetFromSockadr(const void *addr, size_t addr_size, uint16 *punPort )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: Initialize from a string representation of either an m_IPv4Bytes or ipv6
//			address. Optionally can return the port number, if any was found 
//			in the string.
//-----------------------------------------------------------------------------
bool CIPAddress::SetFromString( const char *pch, uint16 *punPort )
{ __builtin_trap() /* STUB: not implemented */; }
//---------------------------------------------------------------------------------
//
// CIPAndPort
//
//---------------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Purpose: Convert the given IP+port combination to a string representation.
//-----------------------------------------------------------------------------
void CIPAndPort::ToString( char *pchBuffer, uint32 unBufferSize, bool baseOnly ) const
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: Has a port value been set
//-----------------------------------------------------------------------------
bool CIPAndPort::HasPort() const
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
// Purpose: Legacy - only valid if both the IP and the Port are set
//-----------------------------------------------------------------------------
bool CIPAndPort::IsValid() const
{ __builtin_trap() /* STUB: not implemented */; }





//-----------------------------------------------------------------------------
// Purpose: Compare m_unIPv4+port combo for equality
//-----------------------------------------------------------------------------
bool CIPAndPort::CompareAdr(const CIPAndPort &a, bool onlyBase) const
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: For sorting lists/trees of IP+port combinations
//-----------------------------------------------------------------------------
bool CIPAndPort::operator<(const CIPAndPort &netadr) const
{ __builtin_trap() /* STUB: not implemented */; }

unsigned int CIPAndPort::GetHashKey( const CIPAndPort &netadr )
{ __builtin_trap() /* STUB: not implemented */; }



//-----------------------------------------------------------------------------
// Purpose: Convert this m_unIPv4+port to a 'sockaddr' structure
//-----------------------------------------------------------------------------
size_t CIPAndPort::ToSockadr(void *addr, size_t addr_size) const
{ __builtin_trap() /* STUB: not implemented */; }




//-----------------------------------------------------------------------------
// Purpose: Convert to an ipv6 sockaddr structure
//-----------------------------------------------------------------------------
#ifndef PLATFORM_NO_IPV6
void CIPAndPort::ToSockadrIPV6(void *addr, size_t addr_size) const
{ __builtin_trap() /* STUB: not implemented */; }
#endif // PLATFORM_NO_IPV6
