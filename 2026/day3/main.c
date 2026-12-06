#include "../common/common.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int row;
    int col;
} Pos;

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    const char* filename = argv[1];
    FILE* stream = fopen(filename, "r");
    if (stream == NULL) {
        perror("fopen");
        return 1;
    }

    size_t tree_count = 0;

    char* line = NULL;
    size_t len = 0;

    for (int row = 0; read_line(stream, &line, &len); row++) {
        for (size_t col = 0; col < len; col++) {
            if (line[col] == '#') tree_count++;
        }
    }

    rewind(stream);

    Pos trees[tree_count];
    int trees_len = 0;

    for (int row = 0; read_line(stream, &line, &len); row++) {
        for (size_t col = 0; col < len; col++) {
            if (line[col] != '#') continue;
            trees[trees_len++] = (Pos){ .row = row, .col = col, };
        }
    }

    int part1 = 0;

    for (size_t i = 0; i < tree_count; i++) {
        Pos t1 = trees[i];
        Pos t2 = {0}, t3 = {0};

        for (size_t j = i + 1; j < tree_count; j++) {
            if (trees[j].row == t1.row) {
                t2 = trees[j];
                int distance = abs(t1.col-t2.col);
                for (size_t j = i + 1; j < tree_count; j++) {
                    if (trees[j].row == t1.row + distance && trees[j].col == t1.col) {
                        t3 = trees[j];
                        for (size_t j = i + 1; j < tree_count; j++) {
                            if (trees[j].col == t2.col && trees[j].row == t3.row) {
                                part1++;
                            }
                        }
                    }
                }
            }
        }
    }

    printf("Part1: %d\n", part1);

    fclose(stream);
    free(line);

    return 0;
}
