
#define ARENA_HEADER_SIZE 128

const u64 arena_default_alignment = sizeof(void*);
const u64 arena_default_commit_size = KB(4);
const u64 arena_default_reserve_size = KB(64);

Arena* arena_alloc(ArenaParams params)
{
    Arena* arena = NULL;

    u64 commit_size = params.commit_size;
    u64 reserve_size = params.reserve_size;

    MemoryInfo info = mem_get_info();

    if (commit_size == 0) commit_size = arena_default_commit_size;
    if (reserve_size == 0) reserve_size = arena_default_commit_size;

    commit_size  = ALIGN_UP_POW2(commit_size, info.page_size);
    reserve_size = ALIGN_UP_POW2(reserve_size, info.page_size);

    void* base = mem_reserve(reserve_size);
    mem_commit(base, commit_size);

    if (base != NULL)
    {
        arena = (Arena*)base;
        arena->current = arena;
        arena->prev = NULL;
        arena->commit_size = commit_size;
        arena->reserve_size = reserve_size;
        arena->base_pos = 0;
        arena->pos = ARENA_HEADER_SIZE;
        arena->committed = commit_size;
        arena->reserved = reserve_size;
        arena->flags = params.flags;
    }

    return arena;
}

void arena_release(Arena* arena)
{
    Arena* a;
    Arena* tmp = NULL;
    for (a = arena->current; a != NULL; a = tmp)
    {
        tmp = a->prev;
        mem_release(a, a->reserved);
    }
}

internal void* arena_push_impl(Arena* arena, u64 size, u64 align, bool zero)
{
    u64 size_to_zero = size;
    Arena* current = arena->current;

    u64 pos_new = ALIGN_UP_POW2(current->pos, align);
    u64 pos_new_end = pos_new + size;

    if (pos_new_end > current->reserved && !(arena->flags & ARENA_NO_CHAIN))
    {
        Arena* new_arena = NULL;
        ArenaParams new_params = {0};

        new_params.commit_size = arena->commit_size;
        new_params.reserve_size = arena->reserve_size;

        if (size > new_params.reserve_size - ARENA_HEADER_SIZE)
        {
            new_params.reserve_size = ALIGN_UP_POW2(size + ARENA_HEADER_SIZE, align);
            new_params.commit_size = new_params.reserve_size;
        }

        new_params.flags = arena->flags;
        new_arena = arena_alloc(new_params);

        new_arena->base_pos = current->base_pos + current->reserved;
        stack_push_n(arena->current, new_arena, prev);

        current = new_arena;
        pos_new = ALIGN_UP_POW2(current->pos, align);
        pos_new_end = pos_new + size;
    }
    else if (arena->committed < pos_new_end)
    {
        u64 commit_size = ALIGN_UP_POW2(pos_new_end, current->commit_size) - current->committed;
        char* commit_start = (char *)current + current->committed;
        mem_commit(commit_start, commit_size);
        current->committed += commit_size;
        size_to_zero = 0;
    }

    void* result = NULL;
    if (current->committed >= pos_new_end)
    {
        result = (char*)current + pos_new;
        current->pos = pos_new_end;

        if (zero) mem_zero(result, size_to_zero);
    }
  
  return result;
}

void* arena_push(Arena* arena, u64 size)
{
    return arena_push_impl(arena, size, arena_default_alignment, 1);
}

void* arena_push_no_zero(Arena* arena, u64 size)
{
    return arena_push_impl(arena, size, arena_default_alignment, 0);
}

void* arena_push_align(Arena* arena, u64 size, u64 align)
{
    return arena_push_impl(arena, size, align, 1);
}

void* arena_push_align_no_zero(Arena* arena, u64 size, u64 align)
{
    return arena_push_impl(arena, size, align, 0);
}

u64 arena_position(Arena *arena)
{
  Arena* current = arena->current;
  return current->base_pos + current->pos;
}

void arena_pop_to(Arena *arena, u64 pos)
{
    pos = max(ARENA_HEADER_SIZE, pos);
    Arena* current = arena->current;

    for (Arena* prev = NULL; current->base_pos >= pos; current = prev)
    {
        prev = current->prev;
        mem_release(current, current->reserved);
    }

    arena->current = current;
    u64 new_pos = pos - current->base_pos;
    assert(new_pos <= current->pos);
    current->pos = new_pos;
}

void arena_clear(Arena* arena)
{
    arena_pop_to(arena, 0);
}

void arena_pop(Arena *arena, u64 amount)
{
    u64 pos_old = arena_position(arena);
    u64 pos_new = pos_old;
    if (amount < pos_old)
    {
        pos_new = pos_old - amount;
    }
    arena_pop_to(arena, pos_new);
}

ArenaTemp arena_temp_begin(Arena* arena)
{
    ArenaTemp temp = {arena, arena->pos};
    return temp;
}

void arena_temp_end(ArenaTemp temp)
{
    arena_pop_to(temp.arena, temp.pos);
}

global thread_local Arena* scratch_arenas[2] = {0};

ArenaTemp arena_scratch_get(Arena** conflicts, u32 num_conflicts) 
{
    i32 scratch_index = -1;

    for (i32 i = 0; i < 2; i++) 
    {
        b32 conflict_found = false;
        for (u32 j = 0; j < num_conflicts; j++) 
        {
            if (scratch_arenas[i] == conflicts[j]) 
            {
                conflict_found = true;
                break;
            }
        }
        if (!conflict_found) 
        {
            scratch_index = i;
            break;
        }
    }

    if (scratch_index == -1) 
    {
        return (ArenaTemp){0};
    }

    if (scratch_arenas[scratch_index] == NULL) 
    {
        scratch_arenas[scratch_index] = arena_alloc((ArenaParams){0});
    }

    return arena_temp_begin(scratch_arenas[scratch_index]);
}

void arena_scratch_release(ArenaTemp scratch) 
{
    arena_temp_end(scratch);
}