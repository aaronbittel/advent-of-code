#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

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

int part1(const char* content, size_t len) {
    const char* pattern = "roygbv";
    const int pattern_len = strlen(pattern);
    int part1 = 0;
    int pos = 0;

    for (int i = 0; i < (int)len-1; i++) {
        char c = content[i];
        int steps = 0;
        while (true) {
            steps += 1;
            pos = (pos+1)%pattern_len;
            if (c == pattern[pos]) {
                break;
            }
        }
        part1 += steps;
    }

    return part1;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    const char* filename = argv[1];

    char* content;
    size_t filesize;
    if (!read_entire_file(filename, &content, &filesize)) {
        return 1;
    }

    printf("Part1: %d\n", part1(content, filesize));

    free(content);

    return 0;
}
