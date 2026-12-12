#include "lmp.h"
#include <string.h>

global LmpVersion G_LmpVersions[] = {LMP_VERSION_1};

internal B32 lmp_version_is_valid(U8 version)
{
    for (U64 i = 0; i < ArrayLength(G_LmpVersions); i++) {
        if (version == G_LmpVersions[i]) {
            return TRUE;
        }
    }

    return FALSE;
}

internal B32 lmp_arg_is_valid(LmpType type, LmpArg arg)
{
    switch (type) {
        case LMP_TYPE_INIT:    return arg >= LMP_ARG_INIT_INIT && arg <= LMP_ARG_INIT_ACCEPT;
        case LMP_TYPE_PING:    return arg == LMP_ARG_PING;
        case LMP_TYPE_SEND:    return arg == LMP_ARG_SEND;
        case LMP_TYPE_TERM:    return arg >= LMP_ARG_TERM_CLEAN && arg <= LMP_ARG_TERM_BUSY;
        case LMP_TYPE_INVALID: return arg >= LMP_ARG_INVALID_VERSION && arg <= LMP_ARG_INVALID_PAYLOAD;
    }

    return FALSE;
}

// lt: INIT and INVALID packets carry exactly one empty payload byte.
internal B32 lmp_type_has_empty_payload(LmpType type)
{
    return type == LMP_TYPE_INIT || type == LMP_TYPE_INVALID;
}

LmpResult lmp_packet_serialize(U8* buffer, U64 size, LmpPacket* packet)
{
    LmpResult result = {0};

    if (buffer == NULL || packet == NULL) {
        result.error = LmpError_BadInput;
        return result;
    }

    if (packet->payload == NULL || packet->payload_length < 1) {
        result.error = LmpError_BadPayload;
        return result;
    }

    if (!lmp_version_is_valid(packet->version)) {
        result.error = LmpError_BadVersion;
        return result;
    }

    if (packet->type < LMP_TYPE_INIT || packet->type > LMP_TYPE_INVALID) {
        result.error = LmpError_BadType;
        return result;
    }

    if (!lmp_arg_is_valid(packet->type, packet->arg)) {
        result.error = LmpError_BadArg;
        return result;
    }

    if (lmp_type_has_empty_payload(packet->type)
        && !(packet->payload_length == 1 && packet->payload[0] == LMP_PAYLOAD_EMPTY)) {
        result.error = LmpError_BadPayload;
        return result;
    }

    U64 total_size = LMP_PACKET_HEADER_SIZE + packet->payload_length + 1;
    if (total_size < LMP_PACKET_MIN_SIZE || total_size > LMP_PACKET_MAX_SIZE || size < total_size) {
        result.error = LmpError_BadSize;
        return result;
    }

    buffer[0] = packet->version;
    buffer[1] = packet->type;
    buffer[2] = packet->arg;
    buffer[3] = packet->flags;

    memcpy(buffer + LMP_PACKET_HEADER_SIZE, packet->payload, packet->payload_length);
    buffer[LMP_PACKET_HEADER_SIZE + packet->payload_length] = LMP_PACKET_TERMINATE;

    result.size = total_size;
    return result;
}

LmpPacket lmp_packet_init()
{
    LmpPacket packet = {0};

    return packet;
}

LmpResult lmp_packet_deserialize(U8* buffer, U64 size, LmpPacket* packet)
{
    LmpResult result = {0};

    if (buffer == NULL || packet == NULL) {
        result.error = LmpError_BadInput;
        return result;
    }

    *packet = lmp_packet_init();

    if (size < LMP_PACKET_MIN_SIZE || size > LMP_PACKET_MAX_SIZE) {
        result.error = LmpError_BadSize;
        return result;
    }

    if (!lmp_version_is_valid(buffer[0])) {
        result.error = LmpError_BadVersion;
        return result;
    }

    if (buffer[1] < LMP_TYPE_INIT || buffer[1] > LMP_TYPE_INVALID) {
        result.error = LmpError_BadType;
        return result;
    }

    if (!lmp_arg_is_valid(buffer[1], buffer[2])) {
        result.error = LmpError_BadArg;
        return result;
    }

    if (buffer[size - 1] != LMP_PACKET_TERMINATE) {
        result.error = LmpError_BadTerminate;
        return result;
    }

    U64 payload_length = size - LMP_PACKET_HEADER_SIZE - 1;
    if (payload_length < 1) {
        result.error = LmpError_BadPayload;
        return result;
    }

    if (lmp_type_has_empty_payload(buffer[1]) && payload_length != 1) {
        result.error = LmpError_BadPayload;
        return result;
    }

    // lt: a one byte payload is always the empty marker.
    if (payload_length == 1 && buffer[LMP_PACKET_HEADER_SIZE] != LMP_PAYLOAD_EMPTY) {
        result.error = LmpError_BadPayload;
        return result;
    }

    packet->version        = buffer[0];
    packet->type           = buffer[1];
    packet->arg            = buffer[2];
    packet->flags          = buffer[3];
    packet->payload        = buffer + LMP_PACKET_HEADER_SIZE;
    packet->payload_length = payload_length;

    result.size = size;
    return result;
}
