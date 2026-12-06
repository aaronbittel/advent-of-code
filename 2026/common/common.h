#ifndef COMMON_H
#define COMMON_H

#include <stdbool.h>
#include <stddef.h>

bool read_entire_file(const char* filename, char **content, size_t* len);

#endif // COMMON_H
