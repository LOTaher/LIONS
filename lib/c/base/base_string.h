#ifndef BASE_STRING_H
#define BASE_STRING_H

#include "base_core.h"
#include "base_arena.h"

//~ lt: String Library

typedef struct {
  U8* str;
  U64 length;
} String8;

#define string_lit(s) \
    (String8){(U8 *)(s), sizeof(s) - 1}
#define string_fmt(s) \
    (int)(s).length, (s).str

extern String8 string_substring(String8 str, U64 start, U64 end);       // Get the substring of a given string.
extern String8 string_cstring(char *str);                               // Convert a C string to a String8.
extern String8 string_copy(String8 str, Arena *arena);                  // Copy a new string in memory.
extern String8 string_concat(String8 str1, String8 str2, Arena *arena); // Concat two strings together.
extern String8 string_create_fmt(Arena *arena, const char *fmt, ...);   // Create a formatted (printf-style) string.
extern B8      string_compare(String8 str1, String8 str2);              // Check whether two strings are equal.
extern B8      string_contains(String8 str, String8 substr);            // Check whether a string contains another.

#endif // BASE_STRING_H
