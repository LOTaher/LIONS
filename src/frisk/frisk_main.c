//- lt: h
#include "base/base_inc.h"
#include "lmp/lmp_inc.h"
#include "http/http_inc.h"
#include "net/net_inc.h"
#include "broker/broker_inc.h"

//- lt: c
#include "base/base_inc.c"
#include "lmp/lmp_inc.c"
#include "http/http_inc.c"
#include "net/net_inc.c"
#include "broker/broker_inc.c"

#include <pthread.h>

int main(void)
{
    BrokerArena = arena_create(LMP_PACKET_MAX_SIZE);

    RequestArena = arena_create(Megabytes(1));

    pthread_t web_server_id;
    pthread_create(&web_server_id, NULL, web_server, NULL);

    // pthread_t broker_id;
    // pthread_create(&broker_id, NULL, (void*)&RequestArena, NULL);

    Socket s = net_init_socket();
    if (s.handle == 0) return 1;

    LmpResult result = {0};
    NetAddr     addr = {0};
    while (TRUE)
    {
        arena_clear(BrokerArena);

        U8* client_conn_buffer = arena_push(BrokerArena, LMP_PACKET_MAX_SIZE);
        LmpPacket client_packet = lmp_packet_init();

        Socket client_conn = net_tcp_accept(s, &addr);
        if (!net_socket_is_valid(client_conn))
        {
            fprintf(stderr, "Recieved bad connection.\n");
            net_socket_close(client_conn);
            continue;
        }

        U32 client_conn_buffer_size = net_get_packet_buffer_size(&client_conn, client_conn_buffer);

        result = lmp_packet_deserialize(client_conn_buffer, client_conn_buffer_size, &client_packet);
        if (result.error != LmpError_None)
        {
            fprintf(stderr, "Error serializing packet: %i.\n", result.error);
            net_socket_close(client_conn);
            continue;
        }

        arena_clear(BrokerArena);

        // parse packet (use headers?)
        NetAddr destination = broker_get_server(&client_packet);

        // send request to server
        Socket server_conn = net_socket_create(NetProtocol_TCP);
        if (!net_socket_is_valid(server_conn))
        {
            fprintf(stderr, "Error initializing server connection.\n");
            net_socket_close(client_conn);
            net_socket_close(server_conn);
            continue;
        }

        B32 connected = net_tcp_connect(server_conn, destination);
        if (!connected)
        {
            fprintf(stderr, "Error connecting to server.\n");
            net_socket_close(client_conn);
            net_socket_close(server_conn);
            continue;
        }

        S32 server_buffer_size = client_packet.payload_length + LMP_PACKET_HEADER_SIZE;
        U8* server_buffer = arena_push(BrokerArena, server_buffer_size);
        result = lmp_packet_serialize(server_buffer, server_buffer_size, &client_packet);
        if (result.error != LmpError_None)
        {
            fprintf(stderr, "Error serializing packet: %i.\n", result.error);
            net_socket_close(server_conn);
            net_socket_close(client_conn);
            continue;
        }

        B32 sent = net_tcp_send_exact(server_conn, server_buffer, server_buffer_size);
        if (!sent)
        {
            fprintf(stderr, "Error sending packet.\n");
            net_socket_close(server_conn);
            net_socket_close(client_conn);
            continue;
        }

        // update web server tables for metrics
        // TODO(lt): find an intuitive way to know which service needs incremented

        net_socket_close(server_conn);
        net_socket_close(client_conn);
    }

    pthread_join(web_server_id, NULL);

    return 0;
}
