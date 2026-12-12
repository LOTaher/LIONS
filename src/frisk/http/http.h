#ifndef HTTP_H
#define HTTP_H

#include "base/base_inc.h"

#if OS_MAC
#define KQUEUE
#endif

#define HTTPSERVER_IMPL
#include "./httpserver.h"

global Arena* RequestArena;

#define SERVER_PORT 8243

internal void*   http_web_server();
internal void    http_request_handler(struct http_request_s* request);
internal String8 http_build_metrics_response();
internal B8      http_is_metric_route(char* request_buffer);

#endif // HTTP_H
