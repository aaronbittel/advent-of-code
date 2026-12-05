#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ARRAY_SIZE 1024

typedef struct {
    int key;
    int value;
} KV;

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

    char* line = NULL;
    size_t line_cap = 0;

    KV arr[ARRAY_SIZE] = {0};
    int arr_len = 0;

    ssize_t nread = 0;
    while ((nread = getline(&line, &line_cap, stream)) != -1) {
        int n = atoi(line);
        if (n == 0) {
            break;
        }

        bool found = false;
        for (int i = 0; i < arr_len; i++) {
            if (arr[i].key == n) {
                arr[i].value++;
                found = true;
                break;
            }
        }

        if (found) continue;

        assert(arr_len < ARRAY_SIZE);
        arr[arr_len++] = (KV){
            .key = n,
            .value = 1,
        };
    }

    if (!feof(stream)) {
        fprintf(stderr, "ERROR: reading from %s\n", filename);
        free(line);
        fclose(stream);
        return 1;
    }

    KV top3[3] = {0};

    for (int i = 0; i < arr_len; i++) {
        for (int j = 0; j < 3; j++) {
            if (arr[i].value > top3[j].value) {
                for (int k = j; k < 2; ++k) {
                    top3[k+1] = top3[k];
                }
                top3[j] = arr[i];
                break;
            }
        }
    }

    int part1 = 1;
    for (int i = 0; i < 3; i++) {
        part1 *= top3[i].key;
    }
    printf("Part1: %d\n", part1);

    KV low3[3] = {0};

    for (int i = 0; i < arr_len; i++) {
        for (int j = 0; j < 3; j++) {
            if (low3[j].key == 0) {
                low3[j] = arr[i];
                break;
            }
            if (arr[i].value < low3[j].value) {
                for (int k = j; k < 2; ++k) {
                    low3[k+1] = low3[k];
                }
                low3[j] = arr[i];
                break;
            }
        }
    }

    int part2 = 1;
    for (int i = 0; i < 3; i++) {
        part2 *= low3[i].key;
    }
    printf("Part2: %d\n", part2);

    free(line);
    fclose(stream);

    return 0;
}
