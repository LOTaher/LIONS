#ifndef BASE_TIME_H
#define BASE_TIME_H

#include "base_core.h"

//~ lt: Time Library

extern U64   time_now_ms(void);               // Monotonic ms for measuring elapsed time.
extern void  time_sleep_ms(U64 ms);           // Pause calling for a number of milliseconds.

#endif // BASE_TIME_H
