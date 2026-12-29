#include <assert.h>
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../common/common.h"

#define ROBOTS   '@'
#define SHELTER  'S'
#define CRYSTALS '#'

static inline size_t MiB(size_t s);
static inline size_t KiB(size_t s);

typedef struct {
    char* data;
    size_t capacity;
    size_t size;
} Arena;

typedef struct {
    char* data;
    size_t rows;
    size_t cols;
} Grid;

Arena arena_init(size_t capacity);
void* arena_alloc(Arena *arena, size_t size);
void* arena_alloc_filled(Arena *arena, int c, size_t size);
void arena_reset(Arena *arena);
void arena_destroy(Arena *arena);

Grid parse_grid(Arena *arena, FILE *stream) {
    arena_reset(arena);

    char *line = NULL;
    size_t len = 0;

    Grid grid = {0};

    while (read_line(stream, &line, &len) && line[0] != '\n') {
        char *data = arena_alloc(arena, len);
        if (grid.data == NULL) {
            grid.data = data;
            grid.cols = len;
        }
        grid.rows += 1;
        memcpy(data, line, len);
    }

    return grid;
}

void grid_print(Grid grid) {
    for (size_t row = 0; row < grid.rows; ++row) {
        for (size_t col = 0; col < grid.cols; ++col) {
            printf("%c", grid.data[row*grid.cols+col]);
        }
        printf("\n");
    }
}

static inline char grid_at(Grid grid, size_t row, size_t col) {
    if (row >= grid.rows || col >= grid.cols) {
        assert(false && "out of bounds");
        return '\0';
    }
    return grid.data[row*grid.cols+col];
}

typedef struct {
    int row;
    int col;
} Point;

typedef struct {
    Point point;
    long steps;
} BfsNode;

static const Point DIRECTIONS[4] = { {-1, 0}, {0, 1}, {1, 0}, {0, -1} };

long bfs(Arena *arena, Grid grid, Point start) {
    bool *visited = arena_alloc_filled(arena, 0, grid.cols*grid.rows*sizeof(*visited));
    BfsNode *queue = arena_alloc(arena, grid.cols*grid.rows*sizeof(*queue));
    queue[0] = (BfsNode){ .point = start, .steps = 0 };
    visited[start.row * grid.cols + start.col] = true;
    size_t read_idx = 0;
    size_t write_idx = 1;

    while (read_idx < write_idx) {
        BfsNode cur = queue[read_idx++];
        if (grid_at(grid, cur.point.row, cur.point.col) == SHELTER) {
            return cur.steps;
        }

        for (size_t i = 0; i < ARRAY_LEN(DIRECTIONS); ++i) {
            Point dir = DIRECTIONS[i];
            Point new_pos = {
                .row = cur.point.row + dir.row, .col = cur.point.col + dir.col
            };
            if (grid_at(grid, new_pos.row, new_pos.col) == CRYSTALS) {
                continue;
            }
            size_t start_idx = new_pos.row * grid.cols + new_pos.col;
            if (visited[start_idx]) continue;
            queue[write_idx++] = (BfsNode){
                .point = new_pos,
                .steps = cur.steps + 1,
            };
            visited[start_idx] = true;
        }
    }

    assert(false && "unreachable");
    return -1;
}

long calculate_total_robot_distance(Grid grid) {
    enum { MAX_ROBOT_COUNT = 20 };

    Point robot_positions[MAX_ROBOT_COUNT] = {0};
    size_t robot_count = 0;

    for (size_t row = 0; row < grid.rows; ++row) {
        for (size_t col = 0; col < grid.cols; ++col) {
            if (grid_at(grid, row, col) == ROBOTS) {
                assert(robot_count < 20);
                robot_positions[robot_count++] = (Point){ .row = row, .col = col };
            }
        }
    }

    Arena arena = arena_init(KiB(200));
    long result = 0;
    for (size_t i = 0; i < robot_count; ++i) {
        Point robot_position = robot_positions[i];
        result += bfs(&arena, grid, robot_position);
        arena_reset(&arena);
    }
    arena_destroy(&arena);

    return result;
}

long part1(FILE *stream) {
    long result = 1;
    Grid grid = {0};
    Arena parse_arena = arena_init(KiB(50));
    while ((grid = parse_grid(&parse_arena, stream)).data != NULL) {
        result *= calculate_total_robot_distance(grid);
    }
    arena_destroy(&parse_arena);
    return result;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];

    FILE *stream = fopen(filename, "r");
    if (stream == NULL) {
        fprintf(stderr,
                "ERROR: could not open file '%s': %s\n", filename, strerror(errno));
        return 1;
    }

    TIME_FMT("%ld", "Part1", part1(stream));

    fclose(stream);
    return 0;
}

static inline size_t MiB(size_t s) {
    return 1024ULL * 1024ULL * s;
}

static inline size_t KiB(size_t s) {
    return 1024ULL * s;
}

Arena arena_init(size_t capacity) {
    char* data = malloc(capacity);
    assert(data != NULL);
    return (Arena){
        .data = data,
        .capacity = capacity,
        .size = 0,
    };
}

void* arena_alloc(Arena *arena, size_t size) {
    assert(arena->capacity - arena->size >= size);
    char *current = arena->data+arena->size;
    arena->size += size;
    return (void*)current;
}

void* arena_alloc_filled(Arena *arena, int c, size_t size) {
    void *data = arena_alloc(arena, size);
    memset(data, c, size);
    return data;
}

void arena_reset(Arena *arena) {
    arena->size = 0;
}

void arena_destroy(Arena *arena) {
    free(arena->data);
    *arena = (Arena){0};
}
