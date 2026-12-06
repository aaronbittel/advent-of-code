#include "../common/common.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int row;
    int col;
} Pos;

int part1(Pos *trees, size_t len) {
    int res = 0;

    for (size_t i = 0; i < len; i++) {
        Pos t1 = trees[i];
        Pos t2 = {0}, t3 = {0};

        for (size_t j = i + 1; j < len; j++) {
            if (trees[j].row == t1.row) {
                t2 = trees[j];
                int distance = abs(t1.col-t2.col);
                for (size_t j = i + 1; j < len; j++) {
                    if (trees[j].row == t1.row + distance && trees[j].col == t1.col) {
                        t3 = trees[j];
                        for (size_t j = i + 1; j < len; j++) {
                            if (trees[j].col == t2.col && trees[j].row == t3.row) {
                                res++;
                            }
                        }
                    }
                }
            }
        }
    }

    return res;
}

bool pos_equal(Pos p1, Pos p2) {
    return p1.row == p2.row && p1.col == p2.col;
}

int part2(Pos *trees, size_t len) {
    int res = 0;

    for (size_t i = 0; i < len; i++) {
        Pos t1 = trees[i];
        Pos t2 = {0}, t3 = {0};

        for (size_t j = i + 1; j < len; j++) {
            if (t1.row <= trees[j].row && t1.col < trees[j].col) {
                t2 = trees[j];
                Pos d = {
                    .col = abs(t1.col-t2.col),
                    .row = abs(t1.row-t2.row),
                };
                Pos t3target = {
                    .col = t2.col - d.row,
                    .row = t2.row + d.col,
                };
                for (size_t j = i + 1; j < len; j++) {
                    if (pos_equal(trees[j], t3target)) {
                        t3 = trees[j];
                        Pos t4target = {
                            .col = t3.col - d.col,
                            .row = t3.row - d.row,
                        };
                        for (size_t j = i + 1; j < len; j++) {
                            if (pos_equal(trees[j], t4target)) {
                                res++;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    return res;
}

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

    printf("Part1: %d\n", part1(trees, tree_count));
    printf("Part2: %d\n", part2(trees, tree_count));

    fclose(stream);
    free(line);

    return 0;
}
