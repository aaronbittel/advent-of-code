#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <time.h>

typedef int64_t int64;
typedef int32_t int32;
typedef int16_t int16;
typedef int8_t  int8;

typedef uint64_t uint64;
typedef uint32_t uint32;
typedef uint16_t uint16;
typedef uint8_t  uint8;

#define TIME(label, f)                                                 \
    do {                                                               \
        struct timespec __start, __end;                                \
        clock_gettime(CLOCK_MONOTONIC, &__start);                      \
        __typeof__(f) res = (f);                                       \
        clock_gettime(CLOCK_MONOTONIC, &__end);                        \
        double elapsed =                                               \
            (__end.tv_sec - __start.tv_sec) +                          \
            (__end.tv_nsec - __start.tv_nsec) / 1e9;                   \
        printf("%s: %d, took %.3fms\n", label, res, elapsed * 1000.0); \
    } while (0)

#define TIME_FMT(fmt, label, f)                                                 \
    do {                                                               \
        struct timespec __start, __end;                                \
        clock_gettime(CLOCK_MONOTONIC, &__start);                      \
        __typeof__(f) res = (f);                                       \
        clock_gettime(CLOCK_MONOTONIC, &__end);                        \
        double elapsed =                                               \
            (__end.tv_sec - __start.tv_sec) +                          \
            (__end.tv_nsec - __start.tv_nsec) / 1e9;                   \
        printf("%s: "fmt", took %.3fms\n", label, res, elapsed * 1000.0); \
    } while (0)

#define TIME_STR(label, f)                                      \
    do {                                                        \
        struct timespec __start, __end;                         \
        clock_gettime(CLOCK_MONOTONIC, &__start);               \
        char *res = (f);                                        \
        clock_gettime(CLOCK_MONOTONIC, &__end);                 \
        double elapsed =                                        \
            (__end.tv_sec - __start.tv_sec) +                   \
            (__end.tv_nsec - __start.tv_nsec) / 1e9;            \
        printf("%s: %s, took %.3fms\n",                         \
                label, res ? res : "(null)", elapsed * 1000.0); \
        free(res);                                              \
    } while (0)

#define DBG(fmt, expr) printf(#expr" = "fmt"\n", (expr))
#define ARRAY_LEN(arr) (sizeof(arr) / sizeof((arr)[0]))
#define UNUSED(v) (void)(v)
#define UNREACHABLE()                                                \
    do {                                                             \
        fprintf(stderr, "%s:%d: UNREACHABLE\n", __FILE__, __LINE__); \
        abort();                                                     \
    } while(0)

static inline int imax(int a, int b) {
    return a > b ? a : b;
}

static inline int imin(int a, int b) {
    return a < b ? a : b;
}

bool read_entire_file(const char* filename, char **content, size_t* len);
bool read_line(FILE* stream, char** line, size_t* len);

typedef struct {
    char* data;
    size_t capacity;
    size_t size;
} Arena;

Arena arena_init(size_t capacity);
void* arena_alloc(Arena *arena, size_t size);
void* arena_alloc_filled(Arena *arena, int c, size_t size);
char *arena_strdup(Arena *arena, char *line);
void arena_reset(Arena *arena);
void arena_destroy(Arena *arena);

static inline size_t MiB(size_t s) { return 1024ULL * 1024ULL * s; }
static inline size_t KiB(size_t s) { return 1024ULL * s; }

#endif // COMMON_H
