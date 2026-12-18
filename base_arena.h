
/* arena.h - virtual memory backed arena allocator

   ACKNOWLEDGMENTS
   
      Adapted from base_arena.h 
      The RAD Debugger Project - Ryan Fleury
      https://github.com/EpicGames/raddebugger
*/

#pragma once

/****************************************************************************
 *          TYPES
 ****************************************************************************/

typedef enum ArenaFlags ArenaFlags;
enum ArenaFlags 
{
    ARENA_NO_CHAIN    = 1 << 0
};

typedef struct ArenaParams ArenaParams;
struct ArenaParams
{
    u64 commit_size;    // size of memory chunks when committing memory from os
    u64 reserve_size;   // size of vmemory address space when reserving memory from os or capacity of backing memory
    ArenaFlags flags;

};

typedef struct Arena Arena;
struct Arena
{
    Arena* prev;
    Arena* current;
    u64 base_pos;
    u64 commit_size;
    u64 reserve_size;
    u64 pos;
    u64 committed;
    u64 reserved;
    ArenaFlags flags;
};

typedef struct ArenaTemp ArenaTemp;
struct ArenaTemp
{
    Arena* arena;
    u64 pos;
};

/****************************************************************************
 *          FUNCTIONS
 ****************************************************************************/

Arena*    arena_alloc            (ArenaParams params);
void      arena_release          (Arena* arena);
                                 
u64       arena_position         (Arena* arena);
u64       arena_commited         (Arena* arena);
u64       arena_reserved         (Arena* arena);

void*     arena_push             (Arena* arena, u64 size);
void*     arena_push_nz          (Arena* arena, u64 size);

void*     arena_push_align       (Arena* arena, u64 size, u64 align);
void*     arena_push_align_nz    (Arena* arena, u64 size, u64 align);

void      arena_pop_to           (Arena* arena, u64 pos);
void      arena_pop              (Arena* arena, u64 size);
void      arena_clear            (Arena* arena);
                                 
ArenaTemp arena_temp_begin       (Arena* arena);
void      arena_temp_end         (ArenaTemp temp);

#define   ARENA_PUSH_ARRAY(arena, type, count)    (type*)arena_push_align((arena), sizeof(type)*(count), alignof(type))
#define   ARENA_PUSH_ARRAY_NZ(arena, type, count) (type*)arena_push_align_no_zero((arena), sizeof(type)*(count), alignof(type))

#define   ARENA_PUSH_STRUCT(arena, type)          (type*)arena_push_align((arena), sizeof(type), alignof(type))
#define   ARENA_PUSH_STRUCT_NZ(arena, type)       (type*)arena_push_align_no_zero((arena), sizeof(type), alignof(type))