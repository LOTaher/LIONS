#ifndef BASE_THREAD_H
#define BASE_THREAD_H

#include "base_core.h"

//~ lt: Thread Library

typedef struct {
    U64 handle; // lt: HANDLE (cast from void*) on wind32, pthread_t on linux
} Thread;

typedef void (*ThreadFunc)(void* arg);

extern Thread thread_create(ThreadFunc func, void* arg);   // Create and start a new thread that is running func(arg).
extern void   thread_join(Thread thread);                  // Block until the thread finishes.

#endif // BASE_THREAD_H
