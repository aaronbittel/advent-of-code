#include <assert.h>
#include <stdbool.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#include "../common/common.h"

#define GRID_AT(y, x) grid->data[(y) * grid->len + (x)]

#define TILE_OBSTRUCTION '#'
#define TILE_DAMAGED '.'
#define TILE_VERTICAL '|'
#define TILE_HORIZONTAL '-'
#define TILE_BOTTOM_RIGHT 'F'
#define TILE_BOTTOM_LEFT '7'
#define TILE_TOP_RIGHT 'L'
#define TILE_TOP_LEFT 'J'

#define fail() assert(false && "unreachable")

typedef struct {
    char *data;
    size_t len;
} Grid;

bool parse(const char *filename, Grid *grid) {
    FILE* stream = NULL;
    char *line = NULL;
    size_t len = 0;
    bool success = false;

    stream = fopen(filename, "r");
    if (stream == NULL) {
        fprintf(stderr, "ERROR: could not open file '%s': %s\n", filename, strerror(errno));
        goto fail;
    }

    if (!read_line(stream, &line, &len)) {
        fprintf(stderr, "ERROR: could not read line from '%s'\n", filename);
        goto fail;
    }

    grid->len = len;
    grid->data = malloc(len * len * sizeof(*grid));
    if (grid->data == NULL) goto fail;

    for (size_t i = 0; i < len; ++i) {
        grid->data[i] = line[i];
    }

    for (size_t y = 1; read_line(stream, &line, &len); ++y) {
        for (size_t x = 0; x < len; ++x) {
            GRID_AT(y, x) = line[x];
        }
    }

    success = true;

fail:
    if (line) free(line);
    if (stream) fclose(stream);
    return success;
}

typedef struct {
    int y;
    int x;
} Direction;

#define TOP    0
#define BOTTOM 1
#define RIGHT  2
#define LEFT   3

static const Direction DIRECTIONS[4] = { {-1, 0}, {1, 0}, {0, 1}, {0, -1} };

#define is_dir(d1, d2) ((d1).x == (d2).x && (d1).y == (d2).y)

typedef enum {
    CONN_BLOCKED = 0,
    CONN_INCOMING,
    CONN_OPEN,
} ConnType;

ConnType get_neighbor_type(char tile, Direction dir) {
    switch (tile) {
        case TILE_OBSTRUCTION: return CONN_BLOCKED;
        case TILE_DAMAGED: return CONN_OPEN;
        case TILE_VERTICAL: return (dir.y != 0) ? CONN_INCOMING : CONN_BLOCKED;
        case TILE_HORIZONTAL: return (dir.x != 0) ? CONN_INCOMING : CONN_BLOCKED;
        case TILE_BOTTOM_RIGHT:
            return (is_dir(dir, DIRECTIONS[LEFT]) ||
                    is_dir(dir, DIRECTIONS[TOP]))
                ? CONN_INCOMING
                : CONN_BLOCKED;
        case TILE_BOTTOM_LEFT:
            return (is_dir(dir, DIRECTIONS[RIGHT]) ||
                    is_dir(dir, DIRECTIONS[TOP]))
                ? CONN_INCOMING
                : CONN_BLOCKED;
        case TILE_TOP_RIGHT:
            return (is_dir(dir, DIRECTIONS[LEFT]) ||
                    is_dir(dir, DIRECTIONS[BOTTOM]))
                ? CONN_INCOMING
                : CONN_BLOCKED;
        case TILE_TOP_LEFT:
            return (is_dir(dir, DIRECTIONS[RIGHT]) ||
                    is_dir(dir, DIRECTIONS[BOTTOM]))
                ? CONN_INCOMING
                : CONN_BLOCKED;
        default: fail();
    }
}

void get_neighbor_types(Grid *grid, int y, int x, ConnType neighbor_types[static 4]) {
    for (size_t i = 0; i < 4; ++i) {
        int dy = DIRECTIONS[i].y;
        int dx = DIRECTIONS[i].x;
        int ny = y + dy;
        int nx = x + dx;
        if (ny < 0 || ny >= (int)grid->len || nx < 0 || nx >= (int)grid->len) continue;
        neighbor_types[i] = get_neighbor_type(GRID_AT(ny, nx), DIRECTIONS[i]);
    }
}

char connect(int idx1, int idx2) {
    switch (idx1) {
        case TOP:
            switch (idx2) {
                case TOP: fail();
                case BOTTOM: return TILE_VERTICAL;
                case RIGHT: return TILE_TOP_RIGHT;
                case LEFT: return TILE_TOP_LEFT;
                default: fail();
            };
        case BOTTOM:
            switch (idx2) {
                case TOP: return TILE_VERTICAL;
                case BOTTOM: fail();
                case RIGHT: return TILE_BOTTOM_RIGHT;
                case LEFT: return TILE_BOTTOM_LEFT;
                default: fail();
            };
        case RIGHT:
            switch (idx2) {
                case TOP: return TILE_TOP_RIGHT;
                case BOTTOM: return TILE_BOTTOM_RIGHT;
                case RIGHT: fail();
                case LEFT: return TILE_HORIZONTAL;
                default: fail();
            };
        case LEFT:
            switch (idx2) {
                case TOP: return TILE_TOP_LEFT;
                case BOTTOM: return TILE_BOTTOM_LEFT;
                case RIGHT: return TILE_HORIZONTAL;
                case LEFT: fail();
                default: fail();
            };
        default: fail();
    }

    fail();
}

char get_connect_tile(ConnType neighbor_types[static 4]) {
    int incoming_idx1 = -1;
    int incoming_idx2 = -1;
    int open_idx1 = -1;
    int open_idx2 = -1;
    for (size_t i = 0; i < 4; ++i) {
        if (neighbor_types[i] == CONN_INCOMING) {
            if (incoming_idx1 == -1) {
                incoming_idx1 = i;
            } else {
                assert(incoming_idx2 == -1);
                incoming_idx2 = i;
            }
        } else if (neighbor_types[i] == CONN_OPEN) {
            if (open_idx1 == -1) {
                open_idx1 = i;
            } else if (open_idx2 == -1) {
                open_idx2 = i;
            } else {
                return '\0';
            }
        }
    }

    if (incoming_idx1 != -1 && incoming_idx2 != -1) {
        return connect(incoming_idx1, incoming_idx2);
    }

    if (incoming_idx1 != -1 && incoming_idx2 == -1 && open_idx2 == -1) {
        assert(open_idx1 != -1);
        return connect(incoming_idx1, open_idx1);
    }

    if (incoming_idx1 == -1 && open_idx2 != -1) {
        assert(open_idx1 != -1);
        return connect(open_idx1, open_idx2);
    }

    return '\0';
}

void grid_print(Grid *grid) {
    for (size_t y = 0; y < grid->len; ++y) {
        for (size_t x = 0; x < grid->len; ++x) {
            printf("%c", GRID_AT(y, x));
        }
        printf("\n");
    }
}

int tile_print_time(char tile, int y, int x) {
    int position_factor = 1 + y + 1000 * x;
    int base = 0;
    switch (tile) {
        case TILE_VERTICAL: base = 2; break;
        case TILE_HORIZONTAL: base = 3; break;
        case TILE_BOTTOM_RIGHT: base = 5; break;
        case TILE_BOTTOM_LEFT: base = 7; break;
        case TILE_TOP_RIGHT: base = 11; break;
        case TILE_TOP_LEFT: base = 13; break;
        default: fail();
    }
    return base * position_factor;
}

long part1(Grid *grid) {
    bool updated = false;
    do {
        updated = false;
        for (size_t y = 0; y < grid->len; ++y) {
            for (size_t x = 0; x < grid->len; ++x) {
                if (GRID_AT(y, x) != TILE_DAMAGED) continue;
                ConnType neighbor_types[4] = {0};
                get_neighbor_types(grid, y, x, neighbor_types);
                char conn_tile = get_connect_tile(neighbor_types);
                if (conn_tile != '\0') {
                    updated = true;
                    GRID_AT(y, x) = conn_tile;
                }
            }
        }
    } while (updated);

    long result = 0;
    for (size_t y = 0; y < grid->len; ++y) {
        for (size_t x = 0; x < grid->len; ++x) {
            char tile = GRID_AT(y, x);
            if (tile == TILE_DAMAGED || tile == TILE_OBSTRUCTION) continue;
            result += tile_print_time(tile, y, x);
        }
    }

    return result;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];
    Grid grid = {0};
    if (!parse(filename, &grid)) {
        fprintf(stderr, "ERROR: could not parse grid\n");
        return 1;
    }

    TIME_FMT("%ld", "Part1", part1(&grid));

    free(grid.data);

    return 0;
}
