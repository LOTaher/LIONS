#include <stdio.h>

//- [h]
#include "base/base_inc.h"
#include "lmp/lmp_inc.h"
#include "mosquitto/mosquitto_inc.h"
#include "net/net_inc.h"

//- [c]
#include "base/base_inc.c"
#include "lmp/lmp_inc.c"
#include "mosquitto/mosquitto_inc.c"
#include "net/net_inc.c"

global String8 MosquittoHost  = string_lit("100.109.120.90");
global S32     MosquittoPort  = 1883;
global String8 LightsTopicSet = string_lit("zigbee2mqtt/bedroom_lights/set");

int main(void)
{
    Arena* arena = arena_create(LMP_PACKET_MAX_SIZE);

    B32 mosquitto_ready = mosquitto_init(MosquittoHost, MosquittoPort);
    if (!mosquitto_ready)
    {
        fprintf(stderr, "Error connecting to mosquitto\n");
        return 1;
    }

    Socket s = net_init_socket();
    if (s.handle == 0) return 1;

    mosquitto_run_loop();

    LmpResult result = {0};
    NetAddr     addr = {0};
    while (TRUE)
    {
        arena_clear(arena);

        U8* buffer = arena_push(arena, LMP_PACKET_MAX_SIZE);
        LmpPacket packet = lmp_packet_init();

        Socket conn = net_tcp_accept(s, &addr);
        if (!net_socket_is_valid(conn))
        {
            fprintf(stderr, "Recieved bad connection.\n");
            net_socket_close(conn);
            continue;
        }

        U32 buffer_size = net_get_packet_buffer_size(&conn, buffer);

        result = lmp_packet_deserialize(buffer, buffer_size, &packet);
        if (result.error != LmpError_None)
        {
            fprintf(stderr, "Error serializing packet: %i.\n", result.error);
            net_socket_close(conn);
            continue;
        }

        mosquitto_send(&packet, LightsTopicSet);

        fprintf(stdout, "Sent payload to topic: %.*s\n", string_fmt(LightsTopicSet));
        net_socket_close(conn);
    }

    net_shutdown();
    arena_destroy(arena);

    return 0;
}
