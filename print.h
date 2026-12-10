
#pragma once

#if COMPILER_CLANG || COMPILER_GCC
    #define printf_format(fmt_index, first_arg) __attribute__((format(printf, fmt_index, first_arg)))
#elif defined(COMPILER_MSVC)
    #define printf_format(fmt_index, first_arg)
#else
    #define printf_format(fmt_index, first_arg)
#endif

#define println(fmt, ...)  print(fmt "\n", __VA_ARGS__)
#define eprintln(fmt, ...) eprint(fmt "\n", __VA_ARGS__)
#define fprintln(fmt, ...) fprint(file, fmt "\n", __VA_ARGS__)

int     print       (const char* fmt, ...) printf_format(1, 2);
int     eprint      (const char* fmt, ...) printf_format(1, 2);
int     fprint      (File file, const char* fmt, ...) printf_format(2, 3);

int     bprint      (char* buf, const char* fmt, ...) printf_format(2, 3);
int     bnprint     (char* buf, int max, const char* fmt, ...) printf_format(3, 4);
int     aprint      (Arena* arena, const char* fmt, ...) printf_format(2, 3);

int     fprintv     (File file, const char* fmt, va_list ap);
int     bprintv     (char* buf, const char* fmt, va_list ap);
int     bnprintv    (char* buf, int max, const char* fmt, va_list ap);

int     print_bytes_needed (const char* fmt, ...) printf_format(1, 2);

