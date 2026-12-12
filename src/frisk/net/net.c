#include <stdio.h>

#include "lmp/lmp_inc.h"

#include "net.h"

global U32 Port = 69420;

internal Socket net_init_socket()
{
    Socket s = net_socket_create(NetProtocol_TCP);
    Socket error_s = {0};
    if (!net_socket_is_valid(s))
    {
        fprintf(stderr, "Error creating socket\n");
        return error_s;
    }

    B32 b = net_socket_bind(s, Port);
    if (!b)
    {
        fprintf(stderr, "Error binding to port\n");
        return error_s;
    }

    B32 l = net_tcp_listen(s, 15);
    if (!l)
    {
        fprintf(stderr, "Error listening to socket\n");
        return error_s;
    }

    return s;
}

internal U32 net_get_packet_buffer_size(Socket* conn, U8* buffer)
{
    U32 request_size = 0;

    // lt: recv may return a packet in pieces; append each piece after the last.
    while (request_size < LMP_PACKET_MAX_SIZE)
    {
        S64 n = net_tcp_recv(*conn, buffer + request_size, LMP_PACKET_MAX_SIZE - request_size);
        if (n <= 0) return 0; // lt: peer closed or error

        for (U32 i = request_size; i < request_size + (U32)n; i++)
        {
            if (buffer[i] == LMP_PACKET_TERMINATE) return i + 1;
        }

        request_size += (U32)n;
    }

    return 0; // lt: no terminator within LMP_PACKET_MAX_SIZE
}

