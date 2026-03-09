#include "std.h"
#include <stdio.h>


typedef struct {
    u8* data;
    u64 size;
} buffer;


buffer obj_load(mem_arena* arena, string_8 path) {
    FILE* f = fopen((char*)path.str, "rb");
    if(!f) {
        return (buffer){ 0 };
    }
    fseek(f, 0, SEEK_END);
    u64 size = (u64)ftell(f);
    fseek(f, 0, SEEK_SET);

    u8* data = PUSH_ARRAY(arena, u8, size+1);

    fread(data, 1, size, f);
    fclose(f);
    data[size] = 0;

    return (buffer) {.data = data, .size = size};
}

string_8 parse_buffer_str8(buffer* buf) {
    if (!buf) {
        return (string_8){0};
    }
    return (string_8){ .size = buf->size, .str = buf->data };
}

void parse_args(u32 argc, char** argv) {
    for(u32 i = 0; i < argc; ++i) {
        printf("%s \n", argv[i]);
    }
}


int main(int argc, char **argv) {

    parse_args((u32)argc, argv);

    mem_arena *arena = arena_create(MByte(5));

    buffer file_buffer = obj_load(arena, STR8_LIT("white_mesh.obj"));



    printf("%.*s", STR8_FMT(parse_buffer_str8(&file_buffer)));

    //ARENA_MEM_PRINT(arena);

    arena_destroy(arena);

}
