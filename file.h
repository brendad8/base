
#pragma once

/****************************************************************************
 *          TYPES
 ****************************************************************************/

typedef struct 
{
   u64  fd;

} File;

typedef int FileAccessFlags;
enum
{
    FileAccess_Read       = 1 << 0,
    FileAccess_Write      = 1 << 1,
    FileAccess_Execute    = 1 << 2,
    FileAccess_Append     = 1 << 3,
    FileAccess_ShareRead  = 1 << 4,
    FileAccess_ShareWrite = 1 << 5
};

// typedef int FileIterFlags;
// enum
// {
//   FILE_ITER_SKIP_DIRS    = (1 << 0),
//   FILE_ITER_SKIP_FILES   = (1 << 1),
//   FILE_ITER_SKIP_HIDDEN  = (1 << 2),
//   FILE_ITER_DONE         = (1 << 31)
// };
//
// typedef struct
// {
//   FileIterFlags flags;
//   u8 memory[800];
//
// } FileIter;
//
//
// typedef int FilePropertyFlags;
// enum
// {
//     FILE_PROPERTY_DIR = (1 << 0)
// };
//
// typedef struct
// {
//     int64 file_size;
//     DenseTime created; 
//     DenseTime modified;
//     FilePropertyFlags flags;
//
// } FileProperties;
//
// typedef struct 
// {
//     string name;
//     FileProperties properties;
//
// } FileInfo;

/****************************************************************************
 *          FUNCTIONS
 ****************************************************************************/

File   file_stdin       (void);
File   file_stdout      (void);
File   file_stderr      (void);

File   file_open        (String8 path, FileAccessFlags flags);
void   file_close       (File file);

int    file_write       (File file, const u8* buf, int size);
int    file_read        (File file, u8* buf, int size);
String8    file_read_all    (File file, Arena* arena);

u64    file_get_size    (File file);
