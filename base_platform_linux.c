


/****************************************************************************
 *          MEMORY
 ****************************************************************************/

MemoryInfo mem_get_info(void)
{
    VirtualMemoryInfo info = {0};
    u64 page_size = (u64)sysconf(_SC_PAGESIZE);
    info.page_size = page_size;
    info.allocation_granularity = page_size;
    return info;
}

void* mem_reserve(u64 size)
{
    void* result = NULL;
    VirtualMemoryInfo info = vm_get_info();
    size = ARENA_ALIGN_UP_POW2(size, info.allocation_granularity);
    ptr = mmap(NULL, size, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    return ptr;
}

bool mem_commit(void* ptr, u64 size)
{
    VirtualMemoryInfo info = vm_get_info();
    size = ARENA_ALIGN_UP_POW2(size, info.page_size);
    int result = mprotect(ptr, size, PROT_READ | PROT_WRITE);
    return (result == 0);
}

bool mem_decommit(void* ptr, u64 size)
{
    VirtualMemoryInfo info = vm_get_info();
    size = ARENA_ALIGN_UP_POW2(size, info.page_size);
    int result = madvise(ptr, size, MADV_DONTNEED);
    mprotect(ptr, size, PROT_NONE);
    return (result == 0);
}

void mem_release(void* ptr, u64 size)
{
    munmap(ptr, size);
}

/****************************************************************************
 *          FILE
 ****************************************************************************/

File file_stdin(void)
{
    File result = {0};
    result.fd = (u64)STDIN_FILENO;
    return result;
}

File file_stdout(void)
{
    File result = {0};
    result.fd = (u64)STDOUT_FILENO;
    return result;
}

File file_stderr(void)
{
    File result = {0};
    result.fd = (u64)STDERR_FILENO;
    return result;
}

File file_open(const u8* path, FileAccessFlags flags)
{
    File result = {0};
    int open_flags = 0;
    if ((flags & FileAccess_Read) && (flags & FileAccess_Write))
        open_flags = O_RDWR;
    else if (flags & FileAccess_Write)
        open_flags = O_WRONLY;
    else if (flags & FileAccess_Read)
        open_flags = O_RDONLY;
    if (flags & FileAccess_Append)
        open_flags |= O_APPEND;
    if (flags & (FileAccess_Write | FileAccess_Append))
        open_flags |= O_CREAT;
    open_flags |= O_CLOEXEC;
    int fd = open((char *)path, open_flags, 0755);
    if(fd != -1)
    {
        result.fd = fd;
    }
    return result;
}

void file_close(File file)
{
    close(file.fd);
    file.fd = 0;
}

int file_write(File file, const u8* buf, int len)
{
    int result;
    result = (int)write((int)file.fd, (unsigned char*)buf, (size_t)len);
    return result;
}

int file_read(File file, u8* buf, int len)
{
    int result;
    result = (int)read((int)file.fd, (void*)buf, (size_t)len);
    return result;
}

u64 file_get_size(File file)
{
  i64 result = 0;
  struct stat file_stats = {0};
  int status = fstat(file.fd, &file_stats);
  if (status != -1)
  {
      result = (u64)file_stats.st_size;
  }
  return result;
}

u64 file_get_read_pos(File file)
{
    i64 result = 0;
    off_t pos = lseek((int)file.fd, 0, SEEK_CUR);
    if (pos == (off_t)-1)
        result = -1;
    else 
        result = (u64)pos;
    return result;
}
