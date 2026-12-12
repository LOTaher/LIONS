#ifndef BASE_ARENA_H
#define BASE_ARENA_H

#include "base_core.h"
#include "base_mem.h"

//~ lt: Arena Library

typedef struct {
    U64 capacity;   // Reserved address space
    U64 committed;  // Backed by physical memory
    U64 pos;        // Current allocation offset
} Arena;

typedef struct {
    Arena* arena;
    U64 pos;
} ArenaTemp;

#define ARENA_COMMIT_CHUNK Megabytes(1) // How much memory to commit at a time

extern Arena*     arena_create(U64 capacity);                    // Create an Arena Allocator.
extern void       arena_destroy(Arena* arena);                   // Destroy (free) an Arena.
extern U64        arena_align_forward(U64 pos, U64 alignment);   // Align memory to the next power of 2.
extern void*      arena_push(Arena* arena, U64 size);            // Push new memory onto the Arena.
extern void       arena_clear(Arena* arena);                     // Clear the memory in an Arena.
extern U64        arena_mark(Arena* arena);                      // Mark the current position in an Arena.
extern void       arena_pop(Arena* arena, U64 mark);             // Pop to the memory mark of an Arena.

extern ArenaTemp  arena_temp_begin(Arena* arena);                // Create a Temp_Arena.
extern void       arena_temp_end(ArenaTemp arena);               // Destory a Temp_Arena.

#endif // BASE_ARENA_H
