#ifndef BASE_DA_H
#define BASE_DA_H

#include "base_core.h"
#include "base_arena.h"

//~ lt: Dyamic Array

typedef struct {
    U64    length;
    U64    type_size;
    void*  data;
    Arena* arena;
} DynamicArray;

extern DynamicArray da_create(Arena* arena, U64 type_size, U64 capacity);
extern void         da_push(DynamicArray* arr, void* value);
extern void*        da_get(DynamicArray* arr, U64 index);
extern void         da_clear(DynamicArray *arr);

#endif // BASE_DA_H
