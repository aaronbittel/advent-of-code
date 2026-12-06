#include "common.h"

#include <stdlib.h>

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
