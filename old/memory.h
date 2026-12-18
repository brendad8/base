
#pragma once

/****************************************************************************
 *          TYPES
 ****************************************************************************/

typedef struct
{
    u64 page_size;
    u64 allocation_granularity;

} MemoryInfo;

/****************************************************************************
 *          FUNCTIONS
 ****************************************************************************/

MemoryInfo     mem_get_info   (void);
void*          mem_reserve    (u64 size);
b32            mem_commit     (void* ptr, u64 size);
b32            mem_decommit   (void* ptr, u64 size);
void           mem_release    (void* ptr, u64 size);



