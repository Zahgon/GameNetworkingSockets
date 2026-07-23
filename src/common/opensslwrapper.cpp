//====== Copyright 1996-2010, Valve Corporation, All rights reserved. =======
//
// Purpose: Code for dealing with OpenSSL library
//
//=============================================================================

#include <mutex>
#include <thread>

#include <tier0/dbg.h>
#include "opensslwrapper.h"
#include <openssl/crypto.h>
//#include <openssl/err.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include "crypto.h"

// Statics - all automatically zero-init
int COpenSSLWrapper::m_nInstances;
static std::recursive_mutex *s_pMutexArray;
int COpenSSLWrapper::s_nContextDataIndex;
int COpenSSLWrapper::s_nConnectionDataIndex;

#ifdef _DEBUG
int COpenSSLWrapper::m_nBytesLeaked = 0;
#endif

// Locking structure for OpenSSL usage
struct CRYPTO_dynlock_value
{
	//CThreadMutex m_Mutex;
	std::recursive_mutex m_Mutex;
};

// Custom random number generation.  I am not sure why we are doing this.
// Apparently it was important in earlier versions of OpenSSL, but I am
// doubtful we still need it.  It's deprecated in 3.0.
#if !IsAndroid() && ( OPENSSL_VERSION_NUMBER < 0x30000000 )
#define OPENSSL_CUSTOM_RAND

static int RAND_CryptoGenRandom_bytes( unsigned char *buf, int num ) { __builtin_trap() /* STUB: not implemented */; }
static int RAND_CryptoGenRandom_status() { __builtin_trap() /* STUB: not implemented */; }
static const RAND_METHOD RAND_CryptoGenRandom = 
{
	NULL,						// seed entropy
	RAND_CryptoGenRandom_bytes,	// generate random
	NULL,						// cleanup
	NULL,						// add entropy
	RAND_CryptoGenRandom_bytes,	// generate pseudo-random
	RAND_CryptoGenRandom_status	// status
};

#endif

//-----------------------------------------------------------------------------
// Purpose: Initialize OpenSSL, may call multiple times and will ref count, 
// call COpenSSLWrapper::Shutdown() a matching number of times.
//-----------------------------------------------------------------------------
void COpenSSLWrapper::Initialize()
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: Shutdown OpenSSL, number of calls must match those to COpenSSLWrapper::Initialize()
//-----------------------------------------------------------------------------
void COpenSSLWrapper::Shutdown()
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: OpenSSL callback func needed for threading support
//-----------------------------------------------------------------------------
void COpenSSLWrapper::OpenSSLLockingCallback( int mode, int type, const char *file, int line )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: OpenSSL callback func needed for threading support
//-----------------------------------------------------------------------------
unsigned long COpenSSLWrapper::OpenSSLThreadIDCallback( void )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: OpenSSL callback func needed for threading support
//-----------------------------------------------------------------------------
CRYPTO_dynlock_value* COpenSSLWrapper::OpenSSLDynLockCreateCallback( const char* file, int line )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: OpenSSL callback func needed for threading support
//-----------------------------------------------------------------------------
void COpenSSLWrapper::OpenSSLDynLockDestroyCallback( CRYPTO_dynlock_value * l, const char *file, int line )
{ __builtin_trap() /* STUB: not implemented */; }


//-----------------------------------------------------------------------------
// Purpose: OpenSSL callback func needed for threading support
//-----------------------------------------------------------------------------
void COpenSSLWrapper::OpenSSLDynLockLockCallback( int mode, CRYPTO_dynlock_value *l, const char* file, int line )
{ __builtin_trap() /* STUB: not implemented */; }


#ifdef _DEBUG
//-----------------------------------------------------------------------------
// Purpose: OpenSSL callback func, used to print/track memory leaks in OpenSSL
//-----------------------------------------------------------------------------
void *COpenSSLWrapper::OpenSSLMemLeakCallback( unsigned long order, const char *file, int line, int num_bytes, void * addr )
{ __builtin_trap() /* STUB: not implemented */; }
#endif



#ifdef DBGFLAG_VALIDATE
//-----------------------------------------------------------------------------
// Purpose: validates memory structures
//-----------------------------------------------------------------------------
void COpenSSLWrapper::ValidateStatics( CValidator &validator, const char *pchName )
{ __builtin_trap() /* STUB: not implemented */; }
#endif

