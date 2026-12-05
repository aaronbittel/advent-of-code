#include <stdio.h>
#include <stdbool.h>
#include <string.h>

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    const char* filename = argv[1];

    FILE* stream = fopen(filename, "r");
    if (stream == NULL) {
        perror("fopen");
        return 1;
    }

    if (fseek(stream, 0L, SEEK_END) == -1) {
        perror("fseek seek_end");
        fclose(stream);
        return 1;
    }

    long filesize = ftell(stream);
    if (filesize == -1) {
        perror("ftell");
        fclose(stream);
        return 1;
    }

    if (fseek(stream, 0L, SEEK_SET) == -1) {
        perror("fseek seek_set");
        fclose(stream);
        return 1;
    }

    char content[filesize];
    if (fread(content, (size_t)filesize, 1, stream) != 1) {
        fprintf(stderr, "ERROR: reading file %s of %ld bytes\n", filename, filesize);
        if (feof(stream)) {
            fprintf(stderr, "  Unexpected EOF reached.\n");
        }
        if (ferror(stream)) {
            fprintf(stderr, "  Unexpected error.\n");
        }
        return 1;
    }

    if (fclose(stream) != 0) {
        perror("fclose");
        return 1;
    }

    const char* pattern = "roygbv";
    const int pattern_len = strlen(pattern);
    int part1 = 0;
    int pos = 0;

    for (int i = 0; i < filesize-1; i++) {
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

    printf("Part1: %d\n", part1);

    return 0;
}
