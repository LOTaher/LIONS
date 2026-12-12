#ifndef BASE_NET_H
#define BASE_NET_H

#include "base_core.h"
#include "base_string.h"

//~ lt: Net Library

typedef struct {
    U64 handle; // lt: SOCKET on win32, int fd on linux. it'll be casted inside net_*.c
} Socket;

typedef struct {
    U32 ip;
    U16 port;
} NetAddr;

typedef enum {
    NetProtocol_UDP,
    NetProtocol_TCP,
} NetProtocol;

#define NET_INVALID_SOCKET ((Socket){0})
#define NET_IPv4(a,b,c,d) \
    ((((U32)(a)) << 24) | (((U32)(b)) << 16) | \
     (((U32)(c)) <<  8) |  ((U32)(d)))

extern B32      net_init(void);                                                                 // Platform net init (WSAStartup on win32, nothing on linux)
extern void     net_shutdown(void);                                                          // Platform net shutdown (WSACleanup on win32, nothing on linux)
extern Socket   net_socket_create(NetProtocol protocol);                                     // Create a socket of the given protocol.
extern B32      net_socket_is_valid(Socket sock);                                            // Check whether a socket handle is valid.
extern void     net_socket_close(Socket sock);                                               // Close socket
extern B32      net_socket_bind(Socket sock, U16 port);                                      // Bind a socket to a local port.
extern B32      net_socket_set_blocking(Socket sock, B32 blocking);                          // Set a socket's blocking mode
extern B32      net_would_block(void);                                                       // Check whether the last failed net call failed only because no data was ready.
extern B32      net_resolve(String8 host, U16 port, NetAddr* out_addr);                      // Resolve a hostname/IP string to a NetAddr.
extern B32      net_tcp_listen(Socket sock, S32 backlog);                                    // (TCP) Mark socket as listening.
extern Socket   net_tcp_accept(Socket sock, NetAddr* out_addr);                              // (TCP) Accept an incoming connection.
extern B32      net_tcp_connect(Socket sock, NetAddr addr);                                  // (TCP) Connect to a remote address.
extern S64      net_tcp_send(Socket sock, const void* data, U64 size);                       // (TCP) Send on a connected socket.
extern B32      net_tcp_send_exact(Socket sock, void* buf, U64 send_size);                   // (TCP) Send a specific number of bytes to a connected socket.
extern S64      net_tcp_recv(Socket sock, void* buf, U64 size);                              // (TCP) Receive on a connected socket.
extern B32      net_tcp_recv_exact(Socket sock, void* buf, U64 buffer_size, U64 recv_size);  // (TCP) Recieves a specific number of bytes from a connected socket.
extern S64      net_udp_sendto(Socket sock, const void* data, U64 size, NetAddr addr);       // (UDP) Send to an address.
extern S64      net_udp_recvfrom(Socket sock, void* buf, U64 size, NetAddr* out_addr);       // (UDP) Receive, capturing sender address.

#endif // BASE_NET_H
