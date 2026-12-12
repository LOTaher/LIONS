#ifndef BASE_MEM_H
#define BASE_MEM_H

#include "base_core.h"

//~ lt: Memory Library

extern void* mem_reserve(U64 size);               // Reserve address space without physical commits.
extern B32   mem_commit(void* ptr, U64 size);     // Commit pages and map to physical memory.
extern void  mem_decommit(void* ptr, U64 size);   // Decommit pages.
extern void  mem_release(void* ptr, U64 size);    // Release the reservation.
extern U64   mem_page_size(void);                 // Check the page size of the system.

#endif // BASE_MEM_H
