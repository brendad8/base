
#pragma once

/****************************************************************************
 *          TYPES
 ****************************************************************************/

typedef struct
{
    u64 page_size;
    u64 allocation_granularity;

} MemoryInfo;

typedef struct 
{
   u64 fd;

} File;

typedef int FileAccessFlags;
enum
{
    FILE_ACCESS_READ        = 1 << 0,
    FILE_ACCESS_WRITE       = 1 << 1,
    FILE_ACCESS_EXECUTE     = 1 << 2,
    FILE_ACCESS_APPEND      = 1 << 3,
    FILE_ACCESS_SHARE_READ  = 1 << 4,
    FILE_ACCESS_SHARE_WRITE = 1 << 5
};


/****************************************************************************
 *          FUNCTIONS
 ****************************************************************************/

MemoryInfo    mem_get_info     (void);
void*         mem_reserve      (u64 size);
b32           mem_commit       (void* ptr, u64 size);
b32           mem_decommit     (void* ptr, u64 size);
void          mem_release      (void* ptr, u64 size);

File          file_stdin       (void);
File          file_stdout      (void);
File          file_stderr      (void);
File          file_open        (Str path, FileAccessFlags flags);
void          file_close       (File file);
int           file_write       (File file, const u8* buf, int size);
int           file_read        (File file, u8* buf, int size);
Str           file_read_all    (File file, Arena* arena);
u64           file_get_size    (File file);

