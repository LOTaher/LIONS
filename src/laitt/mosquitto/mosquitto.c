#include "mosquitto.h"

struct mosquitto* G_Mosq = NULL;

B32 mosquitto_init(String8 host, S32 port)
{
    G_Mosq = mosquitto_new(NULL, 1, NULL);
    if (G_Mosq == NULL)
    {
        fprintf(stderr, "Error creating new mosquitto instance");
        return FALSE;
    }
    int c = mosquitto_connect(G_Mosq, (char *)host.str, port, 60);
    if (c != MOSQ_ERR_SUCCESS) {
        fprintf(stderr, "Error connecting to Mosquitto: %i.\n", c);
        return FALSE;
    }

    return TRUE;
}

B32 mosquitto_send(LmpPacket* packet, String8 topic)
{
        if (G_Mosq == NULL)
        {
            fprintf(stderr, "Mosquitto was not initialized\n");
            return FALSE;
        }

        S32 p = mosquitto_publish(G_Mosq, NULL, (char *)topic.str, packet->payload_length,
                                  packet->payload, 0, NULL);
        return p;
}

void mosquitto_run_loop()
{
    mosquitto_loop_start(G_Mosq);
}
