
// NOTE(bcall): without NOUNALIGNED define, zig cc debug programs will panic for known reason. 
#define STB_SPRINTF_NOUNALIGNED
#define STB_SPRINTF_IMPLEMENTATION
#include "third_party/stb_sprintf.h"

internal char* 
print_cb(const char *buf, void* file, int len)
{
    File out = *(File*)file;
    file_write(out, (u8*)buf, len);
    return (char *)buf;
}

int fprintv(File file, const char* fmt, va_list ap)
{
    char buffer[STB_SPRINTF_MIN];
    return stbsp_vsprintfcb(print_cb, &file, buffer, fmt, ap);
}

int fprint(File file, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int ret = fprintv(file, fmt, ap);
    va_end(ap);
    return ret;
}

int print(const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    File out = file_stdout();
    int ret = fprintv(out, fmt, ap);
    va_end(ap);
    return ret;
}

int eprint(const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    File err = file_stderr();
    int ret = fprintv(err, fmt, ap);
    va_end(ap);
    return ret;
}

int bprintv(char* buf, const char *fmt, va_list ap)
{
    return stbsp_vsprintf(buf, fmt, ap);
}

int bprint(char* buf, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int ret = bprintv(buf, fmt, ap);
    va_end(ap);
    return ret;
}

int bnprintv(char* buf, int max, const char *fmt, va_list ap)
{
    return stbsp_vsnprintf(buf, max, fmt, ap);
}

int bnprint(char* buf, int max, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int ret = bnprintv(buf, max, fmt, ap);
    va_end(ap);
    return ret;
}

int print_bytes_neededv(const char *fmt, va_list ap)
{
    return stbsp_vsnprintf(NULL, 0, fmt, ap);
}

int print_bytes_needed(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int result = print_bytes_neededv(fmt, ap);
    va_end(ap);
    return result;
}

String8 aprint(Arena* arena, const char* fmt, ...)
{
    String8 result = {0};
    va_list ap;
    va_start(ap, fmt);

    // NOTE(bcall): plus one for null termination
    u64 size_needed = print_bytes_neededv(fmt, ap) + 1;
    u8* buf = arena_push_array(arena, u8, size_needed);
    if (buf)
    {
        bnprintv((char*)buf, size_needed, fmt, ap);
        buf[size_needed] = '\0';

        result.ptr = buf;
        result.len = size_needed - 1;
    }

    va_end(ap);
    return result;
}
