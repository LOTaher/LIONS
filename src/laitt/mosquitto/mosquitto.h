#include <mosquitto.h>

#include "base/base_inc.h"
#include "lmp/lmp_inc.h"

extern struct mosquitto* G_Mosq;

B32  mosquitto_init(String8 host, S32 port);
B32  mosquitto_send(LmpPacket* packet, String8 topic);
void mosquitto_run_loop(void);
