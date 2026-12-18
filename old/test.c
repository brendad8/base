
#include "base_include.h"
#include "base_include.c"

int main(void)
{
    // tctx_alloc();

    print("hi mom!\n");

    int x = 1000;
    char buf[1024];
    bprint(buf, "int = %d\n", x);
    print("%s\n", buf);

    int needed = print_bytes_needed("%s\n", buf);
    print("needed = %d\n", needed);

    Arena* arena = arena_alloc((ArenaParams){.commit_size = 4 * 1024, .reserve_size = 4 * 1024 });

    void* mem = arena_push(arena, KB(2));
    assert(mem);
    mem = arena_push(arena, KB(2));
    assert(mem);

    arena_release(arena);
    return 0;
}
