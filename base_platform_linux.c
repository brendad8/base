


/****************************************************************************
 *          MEMORY
 ****************************************************************************/

MemoryInfo mem_get_info(void)
{
    MemoryInfo info = {0};
    u64 page_size = (u64)sysconf(_SC_PAGESIZE);
    info.page_size = page_size;
    info.allocation_granularity = page_size;
    return info;
}

void* mem_reserve(u64 size)
{
    void* result = NULL;
    MemoryInfo info = mem_get_info();
    size = ARENA_ALIGN_UP_POW2(size, info.allocation_granularity);
    ptr = mmap(NULL, size, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    return ptr;
}

bool mem_commit(void* ptr, u64 size)
{
    MemoryInfo info = mem_get_info();
    size = ARENA_ALIGN_UP_POW2(size, info.page_size);
    int result = mprotect(ptr, size, PROT_READ | PROT_WRITE);
    return (result == 0);
}

bool mem_decommit(void* ptr, u64 size)
{
    MemoryInfo info = mem_get_info();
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
    if ((flags & FILE_ACCESS_READ) && (flags & FILE_ACCESS_WRITE))
        open_flags = O_RDWR;
    else if (flags & FILE_ACCESS_WRITE)
        open_flags = O_WRONLY;
    else if (flags & FILE_ACCESS_READ)
        open_flags = O_RDONLY;
    if (flags & FILE_ACCESS_APPEND)
        open_flags |= O_APPEND;
    if (flags & (FILE_ACCESS_WRITE | FILE_ACCESS_APPEND))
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

DateTime date_time_now_utc(void)
{
    struct timeval tv;
    gettimeofday(&tv, 0);
    DenseTime now = dense_unix_epoch + (tv.tv_sec * DT_SEC_TO_USEC) + tv.tv_usec;
    return date_time_from_dense(now);
}

DateTime date_time_now_local(void)
{
    struct timeval tv;
    gettimeofday(&tv, 0);
    time_t t = tv.tv_sec;
    struct tm tm_local;
    localtime_r(&t, &tm_local);
    return (DateTime) {
        .year  = tm_local.tm_year + 1900,
        .month = tm_local.tm_mon + 1,
        .day   = tm_local.tm_mday,
        .hour  = tm_local.tm_hour,
        .min   = tm_local.tm_min,
        .sec   = tm_local.tm_sec,
        .msec  = tv.tv_usec / 1000,
        .usec  = tv.tv_usec % 1000
    };
}

b32 date_time_local_to_utc(DateTime local, DateTime* utc)
{
    struct tm tm_local = {
        .tm_sec   = local.sec,
        .tm_min   = local.min,
        .tm_hour  = local.hour,
        .tm_mday  = local.day,
        .tm_mon   = local.month - 1,
        .tm_year  = local.year - 1900,
        .tm_isdst = -1
    };

    time_t t = mktime(&tm_local);

    if (t == (time_t)-1)
        return false;

    struct tm tm_utc;

    if (gmtime_r(&t, &tm_utc) == NULL)
        return false;

    utc->year  = tm_utc.tm_year + 1900;
    utc->month = tm_utc.tm_mon + 1;
    utc->day   = tm_utc.tm_mday;
    utc->hour  = tm_utc.tm_hour;
    utc->min   = tm_utc.tm_min;
    utc->sec   = tm_utc.tm_sec;
    utc->msec  = local.msec;
    utc->usec  = local.usec;

    return true;
}

b32 date_time_utc_to_local(DateTime utc, DateTime* local)
{
    struct tm tm_utc = {
        .tm_sec   = utc.sec,
        .tm_min   = utc.min,
        .tm_hour  = utc.hour,
        .tm_mday  = utc.day,
        .tm_mon   = utc.month - 1,
        .tm_year  = utc.year - 1900,
        .tm_isdst = 0
    };

    time_t t = timegm(&tm_utc);

    if (t == (time_t)-1)
        return false;

    struct tm tm_local;

    if (localtime_r(&t, &tm_local) == NULL)
        return false;

    local->year  = tm_local.tm_year + 1900;
    local->month = tm_local.tm_mon + 1;
    local->day   = tm_local.tm_mday;
    local->hour  = tm_local.tm_hour;
    local->min   = tm_local.tm_min;
    local->sec   = tm_local.tm_sec;
    local->msec  = utc.msec;
    local->usec  = utc.usec;

    return true;
}


