#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "../common/common.h"

typedef struct {
    int row;
    int col;
} Pos;

bool pos_equal(Pos p1, Pos p2) {
    return p1.row == p2.row && p1.col == p2.col;
}

int pos_to_idx(Pos pos, int size) {
    return pos.row * size + pos.col;
}

bool is_tree(bool *trees, int size, Pos pos) {
    if (pos.row < 0 || pos.col < 0 || pos.row >= size || pos.col >= size) return false;
    int idx = pos_to_idx(pos, size);
    if (idx < 0 || idx >= size * size) return false;
    return trees[idx];
}

int part1(bool *tree_grid, int grid_size) {
    int res = 0;

    for (int i = 0; i < (grid_size-1)*grid_size; i++) {
        if (!tree_grid[i]) continue;

        int row = i / grid_size;
        int col = i % grid_size;

        for (int j = row * grid_size + col + 1; j < (row + 1) * grid_size; j++) {
            if (!tree_grid[j]) continue;
            int distance = j - i;

            int t3i = (row + distance) * grid_size + col;
            if (t3i < 0 || t3i >= grid_size*grid_size) continue;

            int t4i = (row + distance) * grid_size + col + distance;
            if (t4i < 0 || t4i >= grid_size*grid_size) continue;

            if (tree_grid[t3i] && tree_grid[t4i]) {
                res++;
            }
        }
    }

    return res;
}

int part2(Pos *trees, size_t len, bool *tree_grid, int grid_size) {
    int res = 0;

    for (size_t i = 0; i < len; i++) {
        Pos t1 = trees[i];

        for (size_t j = i + 1; j < len; j++) {
            if (t1.row <= trees[j].row && t1.col < trees[j].col) {
                Pos t2 = trees[j];
                Pos d = {
                    .col = abs(t1.col-t2.col),
                    .row = abs(t1.row-t2.row),
                };
                Pos t3target = {
                    .col = t2.col - d.row,
                    .row = t2.row + d.col,
                };
                Pos t4target = {
                    .col = t3target.col - d.col,
                    .row = t3target.row - d.row,
                };
                if (is_tree(tree_grid, grid_size, t3target) &&
                        is_tree(tree_grid, grid_size, t4target)) {
                    res++;
                }
            }
        }
    }

    return res;
}

int part2_(bool *tree_grid, int grid_size) {
    int res = 0;

    for (int i = 0; i < (grid_size-1)*grid_size; i++) {
        if (!tree_grid[i]) continue;

        int r1 = i / grid_size;
        int c1 = i % grid_size;

        for (int r2 = r1; r2 < grid_size; ++r2) {
            for (int c2 = c1 + 1; c2 < grid_size; ++c2) {
                if (!tree_grid[r2*grid_size+c2]) continue;

                int rd = r2 - r1;
                int cd = c2 - c1;

                int r3 = r2+cd;
                int c3 = c2-rd;
                if (r3 < 0 || r3 >= grid_size || c3 < 0 || c3 >= grid_size) continue;

                int r4 = r1+cd;
                int c4 = c1-rd;
                if (r4 < 0 || r4 >= grid_size || c4 < 0 || c4 >= grid_size) continue;

                if (tree_grid[r3*grid_size+c3] && tree_grid[r4*grid_size+c4]) {
                    res++;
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
    int grid_size = 0;

    while (read_line(stream, &line, &len)) {
        grid_size = len;
        for (size_t col = 0; col < len; col++) {
            if (line[col] == '#') tree_count++;
        }
    }

    rewind(stream);

    Pos trees[tree_count];
    int trees_len = 0;

    bool tree_grid[grid_size * grid_size];

    for (int row = 0; read_line(stream, &line, &len); row++) {
        for (size_t col = 0; col < len; col++) {
            int i = row * grid_size + col;
            if (line[col] == '#') {
                trees[trees_len++] = (Pos){ .row = row, .col = col, };
                tree_grid[i] = true;
            } else {
                tree_grid[i] = false;
            }
        }
    }

    TIME("Part1", part1(tree_grid, grid_size));
    TIME("Part2", part2(trees, tree_count, tree_grid, grid_size));
    // TIME("Part2_", part2_(tree_grid, grid_size));

    fclose(stream);
    free(line);

    return 0;
}
