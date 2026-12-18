
/****************************************************************************
 *          MEMORY
 ****************************************************************************/

MemoryInfo mem_get_info(void)
{
    MemoryInfo info = {0};
    SYSTEM_INFO sysinfo;
    GetSystemInfo(&sysinfo);
    info.page_size = (u64)sysinfo.dwPageSize;
    info.allocation_granularity = (u64)sysinfo.dwAllocationGranularity;
    return info;
}

void* mem_reserve(u64 size)
{
    void* result = NULL;
    MemoryInfo info = mem_get_info();
    size = align_up_pow2(size, info.allocation_granularity);
    result = VirtualAlloc(NULL, size, MEM_RESERVE, PAGE_NOACCESS);
    return result;
}

b32 mem_commit(void* ptr, u64 size)
{
    MemoryInfo info = mem_get_info();
    size = align_up_pow2(size, info.page_size);
    void* result = VirtualAlloc(ptr, size, MEM_COMMIT, PAGE_READWRITE);
    return (result != NULL);
}

b32 mem_decommit(void* ptr, u64 size)
{
    MemoryInfo info = mem_get_info();
    size = align_up_pow2(size, info.page_size);
    BOOL result = VirtualFree(ptr, size, MEM_DECOMMIT);
    return (result != 0);
}

void mem_release(void* ptr, u64 size)
{
    (void)size;
    VirtualFree(ptr, 0, MEM_RELEASE);
}

/****************************************************************************
 *          FILE
 ****************************************************************************/

File file_stdin(void)
{
    File result = {0};
    result.fd = (u64)GetStdHandle(STD_INPUT_HANDLE);
    return result;
}

File file_stdout(void)
{
    File result = {0};
    result.fd = (u64)GetStdHandle(STD_OUTPUT_HANDLE);
    return result;
}

File file_stderr(void)
{
    File result = {0};
    result.fd = (u64)GetStdHandle(STD_ERROR_HANDLE);
    return result;
}

// TODO(bcall): just do u16 string?
File file_open_(const u8* path, FileAccessFlags flags)
{
    File result = {0};
    DWORD access_flags = 0;
    DWORD share_mode = 0;
    DWORD creation_disposition = OPEN_EXISTING;
    if(flags & FILE_ACCESS_READ)        {access_flags |= GENERIC_READ;}
    if(flags & FILE_ACCESS_WRITE)       {access_flags |= GENERIC_WRITE;}
    if(flags & FILE_ACCESS_EXECUTE)     {access_flags |= GENERIC_EXECUTE;}
    if(flags & FILE_ACCESS_SHARE_READ)  {share_mode |= FILE_SHARE_READ;}
    if(flags & FILE_ACCESS_SHARE_WRITE) {share_mode |= FILE_SHARE_WRITE|FILE_SHARE_DELETE;}
    if(flags & FILE_ACCESS_WRITE)       {creation_disposition = CREATE_ALWAYS;}
    if(flags & FILE_ACCESS_APPEND)      {creation_disposition = OPEN_ALWAYS; access_flags |= FILE_APPEND_DATA; }
    HANDLE handle = CreateFileA(
        (char*)path, 
        access_flags, 
        share_mode, 
        NULL, 
        creation_disposition, 
        FILE_ATTRIBUTE_NORMAL, 
        0
    );
    if(handle != INVALID_HANDLE_VALUE)
    {
        result.fd = (u64)handle;
    }
    else
    {
        DWORD err = GetLastError();
        (void)err;
    }
    return result;
}

// TODO(bcall): just do u16 string?
File file_open(String8 path, FileAccessFlags flags)
{
    File result = {0};
    ArenaTemp temp = arena_scratch_begin(NULL, 0);
    u8* path_temp = ARENA_PUSH_ARRAY(temp.arena, u8, path.len + 1); 
    memcpy(path_temp, path.ptr, path.len);
    path_temp[path.len] = '\0';
    result = file_open_(path_temp, flags);
    arena_scratch_end(temp);
    return result;
}

void file_close(File file)
{
    BOOL result = CloseHandle((HANDLE)file.fd);
    (void)result;
    file.fd = 0;
}

int file_write(File file, const u8* buf, int len)
{
    int result;
    WriteFile((HANDLE)(file.fd), (void*)buf, (DWORD)len, (DWORD*)&result, NULL);
    return result;
}

int file_read(File file, u8* buf, int len)
{
    int result;
    ReadFile((HANDLE)(file.fd), (void*)buf, (DWORD)len, (DWORD*)&result, NULL);
    return result;
}

u64 file_get_size(File file)
{
    i64 result = 0;
    LARGE_INTEGER file_size = {0};
    BOOL success = GetFileSizeEx((HANDLE)file.fd, &file_size);
    if (success)
    {
        result = (u64)file_size.QuadPart;
    }
    return result;
}
