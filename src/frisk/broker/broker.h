#ifndef BROKER_H
#define BROKER_H

#include "base/base_inc.h"
#include "lmp/lmp_inc.h"

#define LAITT_FLAG (1 << 0)

global U32     LaittPort = 1990;
global String8 LaittHost = string_lit("100.109.120.90");
global Arena*  BrokerArena;

NetAddr broker_get_server(LmpPacket* packet);
void    broker_update_metrics(void);

#endif // BROKER_H
