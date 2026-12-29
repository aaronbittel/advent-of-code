#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>

#include "../common/common.h"

#define ARRAY_SIZE 1024

typedef struct {
    int key;
    int value;
} KV;

int part1(KV *arr, int len) {
    KV top3[3] = {0};

    for (int i = 0; i < len; i++) {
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

    int res = 1;
    for (int i = 0; i < 3; i++) {
        res *= top3[i].key;
    }

    return res;
}

int part2(KV *arr, int len) {
    KV low3[3] = {0};

    for (int i = 0; i < len; i++) {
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

    int res = 1;
    for (int i = 0; i < 3; i++) {
        res *= low3[i].key;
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

    TIME("Part1", part1(arr, arr_len));
    TIME("Part2", part2(arr, arr_len));

    free(line);
    fclose(stream);

    return 0;
}
