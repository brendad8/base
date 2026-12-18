
#pragma once

#include "base_defs.h"

#if OS_WINDOWS
    #include <windows.h>
#else
    #include <sys/mman.h>
    #include <unistd.h>
    #include <fcntl.h>
    #include <sys/stat.h>
#endif

#include "base_arena.h"
#include "base_linklist.h"
