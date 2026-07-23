//====== Copyright Valve Corporation, All rights reserved. ====================

#include "steamnetworkingsockets_snp.h"
#include "steamnetworkingsockets_connections.h"
#include "crypto.h"

#include <tier0/valve_tracelogging.h> // Includes windows.h :(  Include this last before memdbgon

TRACELOGGING_DECLARE_PROVIDER( HTraceLogging_SteamNetworkingSockets );

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

namespace SteamNetworkingSocketsLib {

struct SNPAckSerializerHelper
{
	struct Block
	{
		// Acks and nacks count to serialize
		uint32 m_nAck;
		uint32 m_nNack;

		// What to put in the header if we use this as the
		// highest numbered block
		uint32 m_nLatestPktNum; // Lower 32-bits.  We might send even fewer bits
		uint16 m_nEncodedTimeSinceLatestPktNum;

		// Total size of ack data up to this point:
		// header, all previous blocks, and this block
		int16 m_cbTotalEncodedSize;
	};

	enum { k_cbHeaderSize = 5 };
	enum { k_nMaxBlocks = 64 };
	int m_nBlocks;
	int m_nBlocksNeedToAck; // Number of blocks we really need to send now.
	Block m_arBlocks[ k_nMaxBlocks ];

	static uint16 EncodeTimeSince( SteamNetworkingMicroseconds usecNow, SteamNetworkingMicroseconds usecWhenSentLast )
	{ __builtin_trap() /* STUB: not implemented */; }

};

// Fetch ping, and handle two edge cases:
// - if we don't have an estimate, just be relatively conservative
// - clamp to minimum
inline SteamNetworkingMicroseconds GetUsecPingWithFallback( CSteamNetworkConnectionBase *pConnection )
{ __builtin_trap() /* STUB: not implemented */; }


void SSNPSenderState::Shutdown()
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
SSNPSenderState::SSNPSenderState()
{ __builtin_trap() /* STUB: not implemented */; }

#if STEAMNETWORKINGSOCKETS_SNP_PARANOIA > 0
void SSNPSenderState::DebugCheckInFlightPacketMap() const
{ __builtin_trap() /* STUB: not implemented */; }

void SSNPSenderState::DebugCheckReliable() const
{ __builtin_trap() /* STUB: not implemented */; }

#endif

void SSNPSenderState::RemoveRefCountReliableSegment( uint16 hSeg )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
SSNPReceiverState::SSNPReceiverState()
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
void SSNPReceiverState::InitPacketGapMap( int64 nMaxRecvPktNum, SteamNetworkingMicroseconds usecRecvTime )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
void SSNPReceiverState::Shutdown()
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
void CSteamNetworkConnectionBase::SNP_InitializeConnection( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
void CSteamNetworkConnectionBase::SNP_ShutdownConnection()
{ __builtin_trap() /* STUB: not implemented */; }

//-----------------------------------------------------------------------------
int64 CSteamNetworkConnectionBase::SNP_SendMessage( CSteamNetworkingMessage *pSendMessage, SteamNetworkingMicroseconds usecNow, bool *pbThinkImmediately )
{ __builtin_trap() /* STUB: not implemented */; }

EResult CSteamNetworkConnectionBase::SNP_ConfigureLanes( int nLanes, const int *pLanePriorities, const uint16 *pLaneWeights )
{ __builtin_trap() /* STUB: not implemented */; }

EResult CSteamNetworkConnectionBase::SNP_FlushMessage( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionBase::ProcessPlainTextDataChunk( int usecTimeSinceLast, RecvPacketContext_t &ctx )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::SNP_SenderProcessPacketNack( int64 nPktNum, SNPInFlightPacket_t &pkt, const char *pszDebug )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::SNP_QueueReliableSegmentsForRetry( SNPInFlightPacket_t &pkt, int64 nPktNumForDebug, const char *pszDebug )
{ __builtin_trap() /* STUB: not implemented */; }

SteamNetworkingMicroseconds CSteamNetworkConnectionBase::SNP_SenderCheckInFlightPackets( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

struct SNPEncodedSegment
{
	static constexpr int k_cbMaxHdr = 13;
	CSteamNetworkingMessage *m_pMsg;
	int m_cbSegSize; // Number of data bytes (not including header)
	int m_nOffset; // Offset of the start of the segment within the message data
	uint8 m_cbHdr; // Doesn't include any size byte
	uint8 m_hdr[ k_cbMaxHdr ];
	uint16 m_hRetryReliableSeg;

	inline void SetupReliable( CSteamNetworkingMessage *pMsg, int64 nBegin, int64 nEnd, int64 nLastReliableStreamPosEnd )
	{ __builtin_trap() /* STUB: not implemented */; }

	inline void SetupUnreliable( CSteamNetworkingMessage *pMsg, int nOffset, int64 nLastMsgNumForUnreliable )
	{ __builtin_trap() /* STUB: not implemented */; }

};

struct SNPPacketSerializeHelper
{
	uint8 *m_pPayloadEnd;
	int m_nLogLevelPacketDecode;
	int m_cbMaxPlaintextPayload;

	std::pair<int64,SNPInFlightPacket_t> m_insertInflightPkt;
	inline SNPInFlightPacket_t &InFlightPkt() { __builtin_trap() /* STUB: not implemented */; }
	inline SteamNetworkingMicroseconds UsecNow() const { __builtin_trap() /* STUB: not implemented */; }

	SNPAckSerializerHelper m_acks;

	uint8 payload[ k_cbSteamNetworkingSocketsMaxEncryptedPayloadSend ];
};

bool CSteamNetworkConnectionBase::SNP_SendPacket( CConnectionTransport *pTransport, SendPacketContext_t &ctx )
{ __builtin_trap() /* STUB: not implemented */; }

// Base class for a list of segments for the same lane
struct SNPSegmentCollectorLaneBase
{

	vstd::small_vector<SNPEncodedSegment,16> m_vecSegments;

	SNPEncodedSegment *AddUnreliable( CSteamNetworkingMessage *pMsg, int nOffset )
	{ __builtin_trap() /* STUB: not implemented */; }

protected:
	int64 m_nLastMsgNumForUnreliable = 0;
};

template<bool k_bUnreliableOnly> struct SNPSegmentCollectorLane;

// Segment collector: unreliable only
template<> struct SNPSegmentCollectorLane<true> : SNPSegmentCollectorLaneBase
{

	SNPEncodedSegment *AddReliableRetry( uint16 hRelSeg, const SNPSendReliableSegment_t &relSeg )
	{ __builtin_trap() /* STUB: not implemented */; }

	SNPEncodedSegment *AddReliable( CSteamNetworkingMessage *pMsg, int64 nBegin, int64 nEnd )
	{ __builtin_trap() /* STUB: not implemented */; }
};

// Segment collector lane: reliable and unreliable
template<> struct SNPSegmentCollectorLane<false> : SNPSegmentCollectorLaneBase
{

	SNPEncodedSegment *AddReliableRetry( uint16 hRelSeg, const SNPSendReliableSegment_t &relSeg )
	{ __builtin_trap() /* STUB: not implemented */; }

	SNPEncodedSegment *AddReliable( CSteamNetworkingMessage *pMsg, int64 nBegin, int64 nEnd )
	{ __builtin_trap() /* STUB: not implemented */; }

private:
	int64 m_nLastReliableStreamPosEnd = 0;
};

struct SegmentCollectorBase
{
	int m_cbRemainingForSegments; // Note: might temporarily actually go negative by one, because the last segment might need need to encode a size byte
};

// Segment collector: single lane
template<bool k_bUnreliableOnly> struct SNPSegmentCollector<k_bUnreliableOnly,true> : SegmentCollectorBase
{
	using Lane = SNPSegmentCollectorLane<k_bUnreliableOnly>;

	Lane m_singleLane;

	inline Lane *GetLane( int idxLane )
	{ __builtin_trap() /* STUB: not implemented */; }

	inline bool IsEmpty() { __builtin_trap() /* STUB: not implemented */; }

	void UndoLast( Lane *pLane )
	{ __builtin_trap() /* STUB: not implemented */; }

};

// Segment collector: multiple lanes
template<bool k_bUnreliableOnly> struct SNPSegmentCollector<k_bUnreliableOnly,false> : SegmentCollectorBase
{
	using Lane = SNPSegmentCollectorLane<k_bUnreliableOnly>;

	// Packets for a particular lane, tagged with
	struct TaggedLane : Lane
	{
		int m_nLaneID;

		// Lane select header
		uint8 m_cbHdr;
		uint8 m_hdr[7];
	};

	vstd::small_vector<TaggedLane,3> m_vecLanes;

	// If lane 0 is used, what is the index (in m_vecLanes)
	// where we used it.
	int m_idxLane0 = -1;

	inline Lane *GetLane( int nLaneID )
	{ __builtin_trap() /* STUB: not implemented */; }

	inline bool IsEmpty() { __builtin_trap() /* STUB: not implemented */; }

	void UndoLast( Lane *pLane )
	{ __builtin_trap() /* STUB: not implemented */; }
};

template<bool k_bUnreliableOnly>
inline uint8 *CSteamNetworkConnectionBase::SNP_SerializeSegmentArray( uint8 *pPayloadPtr, SNPPacketSerializeHelper &helper, SNPEncodedSegment *pSegBegin, SNPEncodedSegment *pSegEnd, bool bLastLane )
{ __builtin_trap() /* STUB: not implemented */; }

template<bool k_bUnreliableOnly>
uint8 *CSteamNetworkConnectionBase::SNP_SerializeSegments_MultiLane( uint8 *pPayloadPtr, SNPPacketSerializeHelper &helper, SNPSegmentCollector<k_bUnreliableOnly, false> &segmentCollector )
{ __builtin_trap() /* STUB: not implemented */; }

template<>
uint8 *CSteamNetworkConnectionBase::SNP_SerializeSegments<true, true>( uint8 *pPayloadPtr, SNPPacketSerializeHelper &helper, SNPSegmentCollector<true, true> &segmentCollector )
{ __builtin_trap() /* STUB: not implemented */; }

template<>
uint8 *CSteamNetworkConnectionBase::SNP_SerializeSegments<false, true>( uint8 *pPayloadPtr, SNPPacketSerializeHelper &helper, SNPSegmentCollector<false, true> &segmentCollector )
{ __builtin_trap() /* STUB: not implemented */; }

template<>
uint8 *CSteamNetworkConnectionBase::SNP_SerializeSegments<true, false>( uint8 *pPayloadPtr, SNPPacketSerializeHelper &helper, SNPSegmentCollector<true, false> &segmentCollector )
{ __builtin_trap() /* STUB: not implemented */; }

template<>
uint8 *CSteamNetworkConnectionBase::SNP_SerializeSegments<false, false>( uint8 *pPayloadPtr, SNPPacketSerializeHelper &helper, SNPSegmentCollector<false, false> &segmentCollector )
{ __builtin_trap() /* STUB: not implemented */; }

template<bool k_bUnreliableOnly, bool k_bSingleLane>
int CSteamNetworkConnectionBase::SNP_SerializePacketInternal( SNPPacketSerializeHelper &helper )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::SNP_SentNonDataPacket( CConnectionTransport *pTransport, int cbPkt, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::SNP_GatherAckBlocks( SNPPacketSerializeHelper &helper )
{ __builtin_trap() /* STUB: not implemented */; }

uint8 *CSteamNetworkConnectionBase::SNP_SerializeAckBlocks( const SNPPacketSerializeHelper &helper, uint8 *pOut, const uint8 *pOutEnd )
{ __builtin_trap() /* STUB: not implemented */; }

inline uint8 *CSteamNetworkConnectionBase::SNP_SerializeStopWaitingFrame( SNPPacketSerializeHelper &helper, uint8 *pOut )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionBase::SNP_ReceiveUnreliableSegment(
	int64 nMsgNum,
	int nOffset,
	const void *pSegmentData, int cbSegmentSize,
	bool bLastSegmentInMessage,
	int idxLane,
	SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionBase::SNP_ReceiveReliableSegment( int64 nPktNum, int64 nSegBegin, const uint8 *pSegmentData, int cbSegmentSize, int idxLane, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::SNP_RecordReceivedPktNum( int64 nPktNum, SteamNetworkingMicroseconds usecNow, bool bScheduleAck )
{ __builtin_trap() /* STUB: not implemented */; }

int CSteamNetworkConnectionBase::SNP_ClampSendRate()
{ __builtin_trap() /* STUB: not implemented */; }

// Returns next think time
SteamNetworkingMicroseconds CSteamNetworkConnectionBase::SNP_ThinkSendState( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::SNP_TokenBucket_Accumulate( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void SSNPReceiverState::QueueFlushAllAcks( SteamNetworkingMicroseconds usecWhen )
{ __builtin_trap() /* STUB: not implemented */; }

#if STEAMNETWORKINGSOCKETS_SNP_PARANOIA > 0
void CSteamNetworkConnectionBase::SNP_DebugCheckPacketGapMapSentinel() const
{ __builtin_trap() /* STUB: not implemented */; }
#endif

#if STEAMNETWORKINGSOCKETS_SNP_PARANOIA > 1

void SSNPReceiverState::DebugCheckPacketGapMap() const
{ __builtin_trap() /* STUB: not implemented */; }
#endif

SteamNetworkingMicroseconds CSteamNetworkConnectionBase::SNP_TimeWhenWantToSendNextPacket() const
{ __builtin_trap() /* STUB: not implemented */; }

SteamNetworkingMicroseconds CSteamNetworkConnectionBase::SNP_GetNextThinkTime( SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::SNP_PopulateDetailedStats( SteamDatagramLinkStats &info )
{ __builtin_trap() /* STUB: not implemented */; }

void CSteamNetworkConnectionBase::SNP_PopulateRealTimeStatus( SteamNetConnectionRealTimeStatus_t *pStatus, int nLanes, SteamNetConnectionRealTimeLaneStatus_t *pLanes, SteamNetworkingMicroseconds usecNow )
{ __builtin_trap() /* STUB: not implemented */; }

bool CSteamNetworkConnectionBase::SNP_BHasAnyBufferedRecvData() const
{ __builtin_trap() /* STUB: not implemented */; }

} // namespace SteamNetworkingSocketsLib
