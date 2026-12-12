#include "http.h"

internal String8 http_build_metrics_response()
{
    String8 help_string           = string_lit("# HELP lions_requests_total Total number of LIONS requests.");
    String8 type_string           = string_lit("# TYPE lions_requests_total counter");
    String8 lights_service_string = string_lit("# lions_requests_total{service=\"lights\"} 10");
    String8 s2_service_string     = string_lit("# lions_requests_total{service=\"s2\"} 12");

    String8 response_string = string_create_fmt(RequestArena,
                                                "%.*s\n%.*s\n%.*s\n%.*s\n",
                                                string_fmt(help_string), string_fmt(type_string), string_fmt(lights_service_string), string_fmt(s2_service_string));

    arena_clear(RequestArena);

    return response_string;
}

internal B8 http_is_metric_route(char* request_buffer)
{
    String8 request = string_cstring(request_buffer);
    return string_contains(request, string_lit("metrics"));
}

internal void request_handler(struct http_request_s* request)
{
    struct http_response_s* response = http_response_init();

    if (!http_is_metric_route(request->buffer.buf))
    {
        http_response_status(response, 404);
        http_response_header(response, "Content-Type", "text/plain");
        http_respond(request, response);

        return;
    }

    String8 response_payload = http_build_metrics_response();
    http_response_status(response, 200);
    http_response_header(response, "Content-Type", "text/plain");
    http_response_body(response, response_payload.str, response_payload.length);
    http_respond(request, response);

    return;
}

void* web_server()
{
    struct http_server_s* server = http_server_init(SERVER_PORT, request_handler);
    http_server_listen(server);

    return 0;
}
