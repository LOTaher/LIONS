#ifndef LMP_H
#define LMP_H

#include "base/base_inc.h"

////////////////////////////////
//~ lt: Packet Fields

typedef U8 LmpVersion;
typedef U8 LmpType;
typedef U8 LmpArg;
typedef U8 LmpFlag;

// lt: [0] Version
#define LMP_VERSION_1 1

// lt: [1] Type
#define LMP_TYPE_INIT    0x01
#define LMP_TYPE_PING    0x02
#define LMP_TYPE_SEND    0x03
#define LMP_TYPE_TERM    0x04
#define LMP_TYPE_INVALID 0x05

// lt: [2] Argument
#define LMP_ARG_INIT_INIT       0x01
#define LMP_ARG_INIT_ACCEPT     0x02
#define LMP_ARG_PING            0x00
#define LMP_ARG_SEND            0x00
#define LMP_ARG_TERM_CLEAN      0x01
#define LMP_ARG_TERM_BUSY       0x02
#define LMP_ARG_INVALID_VERSION  0x01
#define LMP_ARG_INVALID_TYPE     0x02
#define LMP_ARG_INVALID_MESSAGE  0x03
#define LMP_ARG_INVALID_ARGUMENT 0x04
#define LMP_ARG_INVALID_FLAGS    0x05
#define LMP_ARG_INVALID_PAYLOAD  0x06

// lt: [3] Flags
#define LMP_FLAGS_NONE      0
#define LMP_FLAGS_LOG       (1 << 0)
#define LMP_FLAGS_INCOGNITO (1 << 1)

// lt: [4] Payload
#define LMP_PAYLOAD_EMPTY 0x00

////////////////////////////////
//~ lt: Packet

#define LMP_PACKET_HEADER_SIZE      0x04  // 4
#define LMP_PACKET_MAX_SIZE         0x5DC // 1500
#define LMP_PACKET_MIN_SIZE         0x05  // 5
#define LMP_PACKET_TERMINATE        0x7F
#define LMP_PACKET_PAYLOAD_MAX_SIZE 0x5D7 // 1495

typedef enum {
    LmpError_None,
    LmpError_BadSize,
    LmpError_BadVersion,
    LmpError_BadType,
    LmpError_BadArg,
    LmpError_BadPayload,
    LmpError_BadTerminate,
    LmpError_BadInput,
} LmpError;

typedef struct {
    LmpVersion version;
    LmpType    type;
    LmpArg     arg;
    LmpFlag    flags;

    U8*  payload;
    U64  payload_length;
} LmpPacket;

typedef struct {
    U64      size;
    LmpError error;
} LmpResult;

extern LmpResult lmp_packet_serialize(U8* buffer, U64 size, LmpPacket* packet);                    // Write a packet into buffer. result.size is the bytes written.
extern LmpResult lmp_packet_deserialize(U8* buffer, U64 size, LmpPacket* packet);                  // Read a packet from buffer. The payload points into buffer.

#endif // LMP_H
