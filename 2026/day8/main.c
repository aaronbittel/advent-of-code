#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "../common/common.h"

bool parse(const char *filename, char **seed, int *start, int *length) {
    FILE* stream = fopen(filename, "r");
    if (stream == NULL) return false;

    bool success = false;
    char *line = NULL;
    size_t len = 0;

    if (!read_line(stream, &line, &len)) goto fail;
    *seed = malloc(len);
    if (*seed == NULL) goto fail;
    if (sscanf(line, "Seed: %s", *seed) != 1) goto fail;

    if (!read_line(stream, &line, &len)) goto fail;
    if (sscanf(line, "Password start: %d", start) != 1) goto fail;

    if (!read_line(stream, &line, &len)) goto fail;
    if (sscanf(line, "Password length: %d", length) != 1) goto fail;

    success = true;

fail:
    if (line) free(line);
    if (stream) fclose(stream);
    if (!success && *seed) {
        free(*seed);
        *seed = NULL;
    }
    return success;
}

char* part1(char *seed, int start, int length) {
    char *buf = calloc((start + length) * 2, sizeof(*buf));
    if (buf == NULL) return NULL;

    strcpy(buf, seed);
    size_t len = strlen(seed);

    for (int step = 1; (int)len < start + length; ++step) {
        for (int j = step + step - 1; j >= step; --j) {
            buf[len++] = buf[j-1];
        }
    }

    char *result = malloc(length + 1);
    if (result == NULL) {
        free(buf);
        return NULL;
    }

    strncpy(result, buf+start-1, length-1);
    result[length] = '\0';

    free(buf);
    return result;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];
    char *seed = NULL;
    int start = 0;
    int length = 0;

    if (!parse(filename, &seed, &start, &length)) {
        fprintf(stderr, "ERROR: could not parse file '%s'\n", filename);
        return 1;
    }

    TIME_STR("Part1", part1(seed, start, length));

    free(seed);

    return 0;
}
