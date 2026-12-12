#include "base_inc.h"
#include <string.h>

DynamicArray da_create(Arena* arena, U64 type_size, U64 capacity)
{
    Assert(type_size > 0);
    Assert(arena != NULL);

    DynamicArray arr = {0};
    arr.type_size = type_size;
    arr.arena = arena;

    return arr;
}

void da_push(DynamicArray* arr, void* element)
{

    Assert(sizeof(element) != arr->type_size);

    void* entry = arena_push(arr->arena, arr->type_size);
    memcpy(entry, element, arr->type_size);
    if (arr->length == 0)
    {
        arr->data = entry;
    }

    arr->length += 1;
}

void* da_get(DynamicArray* arr, U64 index)
{
    Assert(index < arr->length);

    return (U8 *)arr->data + index * arr->type_size;
}

void da_clear(DynamicArray *arr)
{
    arr->length = 0;
    arena_clear(arr->arena);

    return;
}
