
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

MemoryInfo    plat_mem_get_info            (void);
void*         plat_mem_reserve             (u64 size);
b32           plat_mem_commit              (void* ptr, u64 size);
b32           plat_mem_decommit            (void* ptr, u64 size);
void          plat_mem_release             (void* ptr, u64 size);

File          plat_file_stdin              (void);
File          plat_file_stdout             (void);
File          plat_file_stderr             (void);
File          plat_file_open               (Str path, FileAccessFlags flags);
void          plat_file_close              (File file);
int           plat_file_write              (File file, const u8* buf, int size);
int           plat_file_read               (File file, u8* buf, int size);
u64           plat_file_get_size           (File file);

DenseTime     plat_dense_time_now_utc      (void);
DenseTime     plat_dense_time_now_local    (void);
DateTime      plat_date_time_now_utc       (void);
DateTime      plat_date_time_now_local     (void);
DateTime      plat_date_time_utc_to_local  (void);
DateTime      plat_date_time_local_to_utc  (void);

