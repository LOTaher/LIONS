#include "./broker.h"

// TODO(lt): going to probably want a flag to parse incognito packets
NetAddr broker_get_server(LmpPacket* packet)
{
    U8 flags = packet->flags;
    NetAddr server_addr = {0};

    if (flags & LAITT_FLAG)
    {
       net_resolve(LaittHost, LaittPort, &server_addr);
    }

    return server_addr;
}

