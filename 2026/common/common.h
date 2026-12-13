#ifndef COMMON_H
#define COMMON_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <time.h>

#define TIME_START()                       \
    struct timespec start, end;            \
    clock_gettime(CLOCK_MONOTONIC, &start) \

#define TIME_END(label)                     \
    clock_gettime(CLOCK_MONOTONIC, &end);   \
    double elapsed =                        \
        (end.tv_sec - start.tv_sec) +       \
        (end.tv_nsec - start.tv_nsec) / 1e9 \

#define TIME(label, f)                                                 \
    do {                                                               \
        TIME_START();                                                  \
        __typeof__(f) res = (f);                                       \
        TIME_END(label);                                               \
        printf("%s: %d, took %.3fms\n", label, res, elapsed * 1000.0); \
    } while (0)                                                        \

#define TIME_STR(label, f)                                      \
    do {                                                        \
        TIME_START();                                           \
        char *res = (f);                                        \
        TIME_END(label);                                        \
        printf("%s: %s, took %.3fms\n",                         \
                label, res ? res : "(null)", elapsed * 1000.0); \
        free(res);                                              \
    } while (0)                                                 \

#define DBG(fmt, expr) printf(#expr" = "fmt"\n", (expr))

static inline int imax(int a, int b) {
    return a > b ? a : b;
}

static inline int imin(int a, int b) {
    return a < b ? a : b;
}

bool read_entire_file(const char* filename, char **content, size_t* len);
bool read_line(FILE* stream, char** line, size_t* len);

#endif // COMMON_H
