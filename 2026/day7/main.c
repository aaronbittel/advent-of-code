#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <search.h>
#include <string.h>

#include "../common/common.h"

typedef enum {
    INST_POSITION,
    INST_OFFSET,
    INST_BETWEEN,
} InstType ;

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int dx;
    int dy;
    char* from;
} Offset;

typedef struct {
    char* point1;
    char* point2;
} Between;

typedef struct {
    InstType type;
    union {
        Point point;
        Offset offset;
        Between between;
    } as;
} Inst;

int count_lines(const char* content, size_t len) {
    int lines = 0;
    for (size_t i = 0; i < len; i++) {
        if (content[i] == '\n') lines++;
    }
    return lines;
}

Inst* make_inst_point(int x, int y) {
    Inst* inst = malloc(sizeof(*inst));
    *inst = (Inst){
        .type = INST_POSITION,
        .as = {
            .point = {
                .x = x,
                .y = y,
            }
        }
    };
    return inst;
}

Inst* make_inst_offset(int dx, int dy, char* from) {
    Inst* inst = malloc(sizeof(*inst));
    *inst = (Inst){
        .type = INST_OFFSET,
        .as = {
            .offset = {
                .dx = dx,
                .dy = dy,
                .from = from,
            }
        }
    };
    return inst;
}

Inst* make_inst_between(char* p1, char* p2) {
    Inst* inst = malloc(sizeof(*inst));
    *inst = (Inst){
        .type = INST_BETWEEN,
        .as = {
            .between = {
                .point1 = p1,
                .point2 = p2,
            }
        }
    };
    return inst;
}

void get_position(char* key, int* x, int* y) {
    ENTRY* item = hsearch((ENTRY){ .key = key }, FIND);
    assert(item != NULL);

    Inst* inst = (Inst*)item->data;
    switch (inst->type) {
        case INST_POSITION:
            {
                *x = inst->as.point.x;
                *y = inst->as.point.y;
                return;
            }
        case INST_OFFSET:
            {
                Offset offset = inst->as.offset;
                int ox, oy;
                get_position(offset.from, &ox, &oy);
                *x = ox + offset.dx;
                *y = oy + offset.dy;
                return;
            }
        case INST_BETWEEN:
            {
                Between between = inst->as.between;
                int p1x, p1y;
                get_position(between.point1, &p1x, &p1y);
                int p2x, p2y;
                get_position(between.point2, &p2x, &p2y);
                // -10, 8; 8, 2
                int dx = abs(p1x - p2x) / 2;
                int dy = abs(p1y - p2y) / 2;
                *x = imin(p1x, p2x) + dx;
                *y = imin(p1y, p2y) + dy;
            }
    }
}

char* part1() {
    int x, y;
    get_position("SHOVEL", &x, &y);
    char* res = malloc(64);
    snprintf(res, 64, "%d,%d", x, y);
    return res;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    const char* filename = argv[1];
    char* content = NULL;
    size_t len = 0;
    if (!read_entire_file(filename, &content, &len)) {
        fprintf(stderr, "ERROR: could not read file %s\n", filename);
        return 1;
    }

    size_t lines = count_lines(content, len);

    char* line_save = NULL;
    char* line = strtok_r(content, "\n", &line_save);

    Inst* insts[lines];

    if (hcreate(lines) == 0) {
        perror("hcreate");
        return 1;
    }

    for (int i = 0; line != NULL; i++) {
        char* token_save = NULL;
        char* key = strtok_r(line, " ", &token_save);

        strtok_r(NULL, " ", &token_save); // "is"
        char* token = strtok_r(NULL, " ", &token_save);

        if (strncmp(token, "at", 2) == 0) {
            char* point = strtok_r(NULL, " ", &token_save);
            int x, y;
            assert(sscanf(point, "%d,%d", &x, &y) == 2);
            insts[i] = make_inst_point(x, y);
        } else if (strncmp(token, "between", 7) == 0) {
            char* p1 = strtok_r(NULL, " ", &token_save);
            strtok_r(NULL, " ", &token_save); // "and"
            char* p2 = strtok_r(NULL, " ", &token_save);
            insts[i] = make_inst_between(p1, p2);
        } else {
            char* delta = token;
            int dx, dy;
            assert(sscanf(delta, "%d,%d", &dx, &dy) == 2);
            strtok_r(NULL, " ", &token_save); // "from"
            char* from = strtok_r(NULL, " ", &token_save);
            insts[i] = make_inst_offset(dx, dy, from);
        }

        assert(hsearch((ENTRY){ .key = key, .data = insts[i] }, ENTER) != NULL);
        line = strtok_r(NULL, "\n", &line_save);
    }

    TIME_STR("Part1", part1());

    for (size_t i = 0; i < lines; i++) {
        free(insts[i]);
    }
    hdestroy();
    free(content);

    return 0;
}
