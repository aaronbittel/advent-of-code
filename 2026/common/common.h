#ifndef COMMON_H
#define COMMON_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <time.h>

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

static inline int imax(int a, int b) {
    return a > b ? a : b;
}

static inline int imin(int a, int b) {
    return a < b ? a : b;
}

bool read_entire_file(const char* filename, char **content, size_t* len);
bool read_line(FILE* stream, char** line, size_t* len);

#endif // COMMON_H
