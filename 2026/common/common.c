#include "common.h"

#include <stdlib.h>
#include <sys/types.h>
#include <string.h>
#include <assert.h>

bool read_entire_file(const char* filename, char **content, size_t* len) {
    FILE* stream = fopen(filename, "r");
    if (stream == NULL) {
        perror("fopen");
        return false;
    }

    if (fseek(stream, 0L, SEEK_END) == -1) {
        perror("fseek seek_end");
        fclose(stream);
        return false;
    }

    long filesize = ftell(stream);
    if (filesize == -1) {
        perror("ftell");
        fclose(stream);
        return false;
    }

    if (fseek(stream, 0L, SEEK_SET) == -1) {
        perror("fseek seek_set");
        fclose(stream);
        return false;
    }

    *content = malloc(filesize);
    if (*content == NULL) {
        perror("malloc");
        fclose(stream);
        return false;
    }

    *len = filesize;

    if (fread(*content, (size_t)filesize, 1, stream) != 1) {
        fprintf(stderr, "ERROR: reading file %s of %ld bytes\n", filename, filesize);
        if (feof(stream)) {
            fprintf(stderr, "  Unexpected EOF reached.\n");
        }
        if (ferror(stream)) {
            fprintf(stderr, "  Unexpected error.\n");
        }
        return false;
    }

    if (fclose(stream) != 0) {
        perror("fclose");
        return false;
    }

    return true;
}

bool read_line(FILE* stream, char** line, size_t* len) {
    ssize_t nread = getline(line, len, stream);
    if (nread == -1) {
        return false;
    }

    *len = nread - 1;

    return true;
}

Arena arena_init(size_t capacity) {
    char* data = malloc(capacity);
    assert(data != NULL);
    return (Arena){
        .data = data,
        .capacity = capacity,
        .size = 0,
    };
}

void* arena_alloc(Arena *arena, size_t size) {
    assert(arena->capacity - arena->size >= size);
    char *current = arena->data+arena->size;
    arena->size += size;
    return (void*)current;
}

void* arena_alloc_filled(Arena *arena, int c, size_t size) {
    void *data = arena_alloc(arena, size);
    memset(data, c, size);
    return data;
}

char *arena_strdup(Arena *arena, char *line) {
    size_t len = strlen(line) + 1;
    char *copy = arena_alloc(arena, len);
    memcpy(copy, line, len);
    return copy;
}

void arena_reset(Arena *arena) {
    arena->size = 0;
}

void arena_destroy(Arena *arena) {
    free(arena->data);
    *arena = (Arena){0};
}
