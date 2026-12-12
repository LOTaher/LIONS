#ifndef BASE_CORE_H
#define BASE_CORE_H

#include <stdint.h>

////////////////////////////////
//~ lt: Base Types & Macros

typedef int8_t   S8;
typedef int16_t  S16;
typedef int32_t  S32;
typedef int64_t  S64;
typedef uint8_t  U8;
typedef uint16_t U16;
typedef uint32_t U32;
typedef uint64_t U64;
typedef S8       B8;
typedef S32      B32;
typedef float    F32;
typedef double   F64;

#define Min(a, b) \
    ((a) < (b) ? (a) : (b))
#define Max(a, b) \
    ((a) > (b) ? (a) : (b))

// lt: don't let A go above X
#define ClampTop(A,X) Min(A,X)
// lt: don't let B go below X
#define ClampBot(B,X) Max(B,X)
#define Clamp(A,X,B) (((X)<(A))?(A):((X)>(B))?(B):(X))

#define Kilobytes(n) \
    ((U64)(n) << 10)
#define Megabytes(n) \
    ((U64)(n) << 20)
#define Gigabytes(n) \
    ((U64)(n) << 30)

#define ArrayLength(arr) \
    (sizeof(arr) / sizeof((arr)[0]))

#define local static
#define global static
#define internal static

#define TRUE 1
#define FALSE 0

////////////////////////////////
//~ lt: Assert

#if defined(_MSC_VER) && !defined(__clang__)
# define Trap() __debugbreak()
#elif defined(__clang__) || defined(__GNUC__)
# define Trap() __builtin_trap()
#else
# error UNSUPPORTED COMPILER
#endif

#define AssertAlways(x) do{if(!(x)) {Trap();}}while(0)

#if BUILD_DEBUG
# define Assert(x) AssertAlways(x)
#else
# define Assert(x) (void)(x)
#endif

#endif // BASE_CORE_H
