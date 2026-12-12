#ifndef NET_CONN_H
#define NET_CONN_H

#include "base/base_inc.h"

internal Socket net_init_socket();
internal U32 net_get_packet_buffer_size(Socket* conn, U8* buffer);

#endif // NET_CONN_H
