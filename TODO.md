

## base future changes

1. remove base_ from files
2. separate out platform specific code
2. format.h -> print.h
3. thread_context to temp memory
4. remove allocator. just use arenas

base/
  - print.c
  - print.h
  - def.h  // everything includes this
  - arena.h
  - arena.c
  - tmp_memory.h
  - tmp_memory.c
  - platform_win32.c
  - platform_posix.c

base/

