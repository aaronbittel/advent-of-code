#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <assert.h>

#include "../common/common.h"

#define LIGHTS_CAPACITY 2048

typedef struct {
    int conns[4];
    int count;
} Light;

int read_num(char** lp) {
    int src = 0;

    while (**lp >= '0' && **lp <= '9') {
        int n = *(*lp)++ - '0';
        src = src * 10 + n;
    }

    return src;
}

int find_maxid(FILE* stream) {
    rewind(stream);
    int max_id = -1;
    char* line = NULL;
    size_t unused = 0;
    while (read_line(stream, &line, &unused)) {
        char* l = line;
        max_id = imax(max_id, read_num(&l));
    }
    return max_id;
}

int bfs(Light* lights, int lights_count, int start, int target, bool* visited) {
    int* queue = malloc(lights_count * sizeof(int));
    assert(queue != NULL);
    int ri = 0;
    int wi = 0;

    visited[start] = true;
    queue[wi++] = start;

    int steps = 0;

    while (ri < wi) {
        int level_size = wi - ri;

        for (int i = 0; i < level_size; i++) {
            int cur = queue[ri++];
            if (cur == target) {
                free(queue);
                return steps;
            }
            for (int j = 0; j < lights[cur].count; j++) {
                int n = lights[cur].conns[j];
                if (visited[n]) continue;
                visited[n] = true;
                queue[wi++] = n;
            }
        }
        steps++;
    }

    free(queue);
    return -1;
}

int distance_to(Light* lights, int lights_count, int start, int target) {
    bool *visited = calloc(lights_count, sizeof(bool));
    assert(visited != NULL);

    int steps = bfs(lights, lights_count, start, target, visited);

    free(visited);
    return steps;
}

bool parse_lights(const char* filename, Light** lights, int* lights_count) {
    FILE* stream = fopen(filename, "r");
    if (stream == NULL) {
        perror("fopen");
        return false;
    }

    *lights_count = find_maxid(stream);
    assert(*lights_count > 0);
    rewind(stream);

    *lights = calloc(*lights_count+1, sizeof(Light));

    char* line = NULL;
    size_t len = 0;
    while (read_line(stream, &line, &len)) {
        char* l = line;
        int src = read_num(&l);
        l += 1; // skip n-
        do {
            int n = read_num(&l);
            (*lights)[src].conns[(*lights)[src].count++] = n;
            (*lights)[n].conns[(*lights)[n].count++] = src;
        } while (*l++ == ',');
    }

    free(line);
    return true;
}

int part1(Light* lights, int lights_count) {
    int corner_ids[4] = {0};
    int corner_ids_count = 0;

    for (int i = 0; i < lights_count; i++) {
        if (lights[i].count == 2) {
            corner_ids[corner_ids_count++] = i;
        }
    }

    for (int i = 0; i < lights_count; i++) {
        if (lights[i].count != 4) continue;
        int d1 = distance_to(lights, lights_count, i, corner_ids[0]);
        int d2 = distance_to(lights, lights_count, i, corner_ids[1]);
        if (d1 != d2) continue;
        int d3 = distance_to(lights, lights_count, i, corner_ids[2]);
        if (d2 != d3) continue;
        int d4 = distance_to(lights, lights_count, i, corner_ids[3]);
        if (d3 != d4) continue;
        return i;
    }

    assert(false && "no solution found");
    return -1;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    const char* filename = argv[1];
    Light* lights = NULL;
    int lights_count = 0;
    if (!parse_lights(filename, &lights, &lights_count)) {
        fprintf(stderr, "ERROR: could not parse lights\n");
        return 1;
    }

    TIME("Part1", part1(lights, lights_count));

    free(lights);

    return 0;
}
