#include <stdio.h>

//- lt: h
#include "base/base_inc.h"
#include "lmp/lmp_inc.h"

//- lt: c
#include "base/base_inc.c"
#include "lmp/lmp_inc.c"

#define LIGHTS_FLAG_LAITT (1 << 0) // lt: frisk routes packets with this flag to laitt

typedef struct {
    String8 name;
    String8 json;
} LightCommand;

global String8 FriskHost = string_lit("10.1.0.1");
global U32     FriskPort = 69420;

global LightCommand Commands[] = {
    { string_lit("on"),       string_lit("{\"state\":\"ON\",\"transition\":0.5}") },
    { string_lit("off"),      string_lit("{\"state\":\"OFF\",\"transition\":0.5}") },

    { string_lit("brightest"), string_lit("{\"state\":\"ON\",\"brightness\":254,\"transition\":0.5}") },
    { string_lit("brighter"),  string_lit("{\"state\":\"ON\",\"brightness\":191,\"transition\":0.5}") },
    { string_lit("darker"),    string_lit("{\"state\":\"ON\",\"brightness\":127,\"transition\":0.5}") },
    { string_lit("darkest"),   string_lit("{\"state\":\"ON\",\"brightness\":63,\"transition\":0.5}") },

    { string_lit("warmest"),  string_lit("{\"color\":{\"x\":0.5267,\"y\":0.4133},\"color_temp\":500,\"brightness\":254,\"transition\":0.5,\"state\":\"ON\"}") },
    { string_lit("warmer"),   string_lit("{\"color\":{\"x\":0.5056,\"y\":0.4152},\"color_temp\":454,\"brightness\":254,\"transition\":0.5,\"state\":\"ON\"}") },
    { string_lit("standard"), string_lit("{\"color\":{\"x\":0.4599,\"y\":0.4106},\"color_temp\":370,\"brightness\":254,\"transition\":0.5,\"state\":\"ON\"}") },
    { string_lit("cooler"),   string_lit("{\"color\":{\"x\":0.3804,\"y\":0.3767},\"color_temp\":250,\"brightness\":254,\"transition\":0.5,\"state\":\"ON\"}") },
    { string_lit("coolest"),  string_lit("{\"color\":{\"x\":0.3131,\"y\":0.3232},\"color_temp\":153,\"brightness\":254,\"transition\":0.5,\"state\":\"ON\"}") },

    { string_lit("bed"),      string_lit("{\"brightness\":31,\"color\":{\"hue\":25,\"saturation\":95,\"x\":0.5267,\"y\":0.4133},\"color_temp\":498,\"transition\":0.5,\"state\":\"ON\"}") },

    // TODO(lt): custom hex colors!
};

internal LightCommand* lights_find_command(String8 name)
{
    for (U64 i = 0; i < ArrayLength(Commands); i++)
    {
        if (string_compare(Commands[i].name, name)) return &Commands[i];
    }

    return NULL;
}

internal void lights_print_usage(void)
{
    fprintf(stderr, "Usage: lights [command]\nCommands:");
    for (U64 i = 0; i < ArrayLength(Commands); i++)
    {
        fprintf(stderr, " %.*s", string_fmt(Commands[i].name));
    }
    fprintf(stderr, "\n");
}

int main(int argc, char** argv)
{
    if (argc != 2)
    {
        lights_print_usage();
        return 1;
    }

    LightCommand* command = lights_find_command(string_cstring(argv[1]));
    if (command == NULL)
    {
        fprintf(stderr, "Error: Bad command\n");
        lights_print_usage();
        return 1;
    }

    Arena* arena = arena_create(LMP_PACKET_MAX_SIZE);

    LmpPacket packet = lmp_packet_init();
    packet.version        = LMP_VERSION_1;
    packet.type           = LMP_TYPE_SEND;
    packet.arg            = LMP_ARG_SEND;
    packet.flags          = LIGHTS_FLAG_LAITT;
    packet.payload        = command->json.str;
    packet.payload_length = command->json.length;

    U8* buffer = arena_push(arena, LMP_PACKET_MAX_SIZE);
    LmpResult result = lmp_packet_serialize(buffer, LMP_PACKET_MAX_SIZE, &packet);
    if (result.error != LmpError_None)
    {
        fprintf(stderr, "Error serializing packet: %i.\n", result.error);
        arena_destroy(arena);
        return 1;
    }

    if (!net_init())
    {
        fprintf(stderr, "Error initializing net\n");
        arena_destroy(arena);
        return 1;
    }

    NetAddr addr = {0};
    if (!net_resolve(FriskHost, FriskPort, &addr))
    {
        fprintf(stderr, "Error resolving frisk address\n");
        arena_destroy(arena);
        return 1;
    }

    Socket s = net_socket_create(NetProtocol_TCP);
    if (!net_socket_is_valid(s))
    {
        fprintf(stderr, "Error creating socket\n");
        arena_destroy(arena);
        return 1;
    }

    if (!net_tcp_connect(s, addr))
    {
        fprintf(stderr, "Error connecting to frisk\n");
        net_socket_close(s);
        arena_destroy(arena);
        return 1;
    }

    B32 sent = net_tcp_send_exact(s, buffer, result.size);
    if (!sent) fprintf(stderr, "Error sending packet\n");

    net_socket_close(s);
    net_shutdown();
    arena_destroy(arena);

    return sent ? 0 : 1;
}
