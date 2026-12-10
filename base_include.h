
#pragma once

#include "core.h"

#if OS_WINDOWS
    #include <windows.h>
#else
    #include <sys/mman.h>
    #include <unistd.h>
    #include <fcntl.h>
    #include <sys/stat.h>
#endif

#include "memory.h"
#include "linklist.h"
#include "arena.h"
#include "string.h"
#include "thread_context.h"
#include "file.h"
#include "print.h"
