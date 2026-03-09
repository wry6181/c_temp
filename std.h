#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int64_t i64;
typedef int32_t i32;
typedef int16_t i16;
typedef int8_t  i8;
typedef uint64_t u64;
typedef uint32_t u32;
typedef uint16_t u16;
typedef uint8_t  u8;
typedef float    f32;
typedef i32      b32;
typedef i8       b8;

#define Byte(n)  (u64)(n)
#define KByte(n) ((u64)(n) << 10)
#define MByte(n) ((u64)(n) << 20)
#define GByte(n) ((u64)(n) << 30)

#define ALIGN_UP_POW2(n, p) (((u64)(n) + ((u64)(p) - 1)) & (~((u64)(p) - 1)))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

#define ARENA_BASE_POS (sizeof(mem_arena))
#define ARENA_ALIGN (sizeof(void *))

typedef struct {
    u64 capacity;
    u64 pos;
} mem_arena;

typedef struct {
    u8 *str;
    u64 size;
} string_8;

#define STR8_FMT(str8) (int)(str8).size, (str8).str
#define STR8_LIT(str) (string_8) { (u8 *)(str), (sizeof(str) - 1) }

#define PUSH_STRUCT(arena, T) (T *)arena_push((arena), sizeof(T), false)
#define PUSH_STRUCT_ZERO(arena, T) (T *)arena_push((arena), sizeof(T), true)
#define PUSH_ARRAY(arena, T, n) (T *)arena_push((arena), sizeof(T) * (n), false)
#define PUSH_ARRAY_ZERO(arena, T, n) (T *)arena_push((arena), sizeof(T) * (n), true)


static inline void *arena_push(mem_arena *arena, u64 size, b32 clear) {
    u64 pos_align = ALIGN_UP_POW2(arena->pos, ARENA_ALIGN);
    u64 new_pos = pos_align + size;

    if (arena == NULL) {
        fprintf(stderr, "Fatal: arena_push called with NULL arena!\n");
        return NULL;
    }

    if (new_pos > arena->capacity) {
        fprintf(stderr, "Fatal: Arena capacity exceeded!\n");
        return NULL;
    }

    arena->pos = new_pos;
    u8 *out = (u8 *)arena + pos_align;
    if (clear) {
        memset(out, 0, size);
    }
    return out;
}

static inline mem_arena *arena_create(u64 capacity) {
    mem_arena *arena = (mem_arena *)malloc(capacity);
    if (arena) {
        arena->capacity = capacity;
        arena->pos = ARENA_BASE_POS;
    }
    return arena;
}

static inline void arena_destroy(mem_arena *arena) {
    free(arena);
}

static inline void arena_pop(mem_arena *arena, u64 size) {
    u64 min_pos = ARENA_BASE_POS;
    if (size > (arena->pos - min_pos)) {
        arena->pos = min_pos;
    } else {
        arena->pos -= size;
    }
}

static inline void arena_pop_to(mem_arena *arena, u64 pos) {
    u64 min_pos = ARENA_BASE_POS;
    arena->pos = MAX(min_pos, pos);
}

static inline void arena_clear(mem_arena *arena) {
    arena->pos = ARENA_BASE_POS;
}

static inline i32 arena_clone(mem_arena* arena_from, mem_arena* arena_to) {
    u64 from_used = arena_from->pos - ARENA_BASE_POS;
    u64 to_available = arena_to->capacity - arena_to->pos;

    if (to_available < from_used) {
        return 1;
    }

    memcpy((u8 *)arena_to + arena_to->pos, (u8 *)arena_from + ARENA_BASE_POS, from_used);
    arena_to->pos += from_used;
    return 0;
}

static inline string_8 str8_substr(string_8 str, u64 start, u64 end) {
    end = MIN(end, str.size);
    start = MIN(start, end);
    return (string_8){.str = str.str + start, .size = end - start};
}

static inline string_8 str8_append(mem_arena* arena, string_8 a, string_8 b) {
    string_8 out;
    out.size = a.size + b.size;
    out.str = (u8*)arena_push(arena, out.size, false);

    if (out.str) {
        memcpy(out.str, a.str, a.size);
        memcpy(out.str + a.size, b.str, b.size);
    }
    return out;
}

static inline void arena_print_mem(string_8 name, mem_arena *arena) {
    u8 *base = (u8 *)arena;
    printf("Arena [ %.*s ] usage: %llu/%llu bytes\n", STR8_FMT(name), arena->pos, arena->capacity);
    for (u64 i = 0; i < arena->pos; ++i) {
        printf("%02X ", base[i]);
        if ((i + 1) % 16 == 0) printf("\n");
    }
    printf("\n");
}
