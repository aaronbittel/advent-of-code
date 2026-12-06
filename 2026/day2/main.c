#include <assert.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "../common/common.h"

const char*  PATTERN     = "roygbv";
const size_t PATTERN_LEN =  6;

int part1(const char* content, size_t len) {
    int part1 = 0;
    int pos = 0;

    for (int i = 0; i < (int)len; i++) {
        char c = content[i];
        int steps = 0;
        while (true) {
            steps += 1;
            pos = (pos+1)%PATTERN_LEN;
            if (c == PATTERN[pos]) {
                break;
            }
        }
        part1 += steps;
    }

    return part1;
}

int pattern_index_of(char c) {
    for (size_t i = 0; i < PATTERN_LEN; i++) {
        if (PATTERN[i] == c) return i;
    }
    assert(false && "UNREACHBLE");
}

typedef struct {
    char   key;
    size_t count;
} KV;

void pattern_init(KV *counts) {
    for (size_t i = 0; i < PATTERN_LEN; i++) {
        counts[i] = (KV){
            .key = PATTERN[i],
            .count = 0,
        };
    }
}

void pattern_count(KV *counts, const char* content, size_t len) {
    for (size_t i = 0; i < len; i++) {
        bool found = false;
        for (size_t j = 0; j < PATTERN_LEN; j++) {
            if (content[i] == counts[j].key) {
                counts[j].count++;
                found = true;
                break;
            }
        }

        assert(found);
    }
}

int part2(const char* content, size_t len) {
    KV counts[PATTERN_LEN];
    pattern_init(counts);
    pattern_count(counts, content, len);

    int result = 0;
    char current = 'r';

    while (true) {
        int max_distance = -1;
        int index = 0;

        int pat_idx = pattern_index_of(current);
        bool found = false;
        for (size_t i = 0; i < PATTERN_LEN; i++) {
            if (counts[i].count <= 0) {
                continue;
            }
            found = true;
            int count_idx = pattern_index_of(counts[i].key);
            int distance = count_idx - pat_idx;
            if (distance <= 0) distance += PATTERN_LEN;
            if (distance > max_distance) {
                max_distance = distance;
                index = i;
            }
        }

        if (!found) break;

        result += max_distance;
        counts[index].count -= 1;
        current = PATTERN[index];
    }

    return result;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    const char* filename = argv[1];

    char* content;
    size_t filesize;
    if (!read_entire_file(filename, &content, &filesize)) {
        return 1;
    }

    filesize -= 1; // remove newline

    printf("Part1: %d\n", part1(content, filesize));
    printf("Part2: %d\n", part2(content, filesize));

    free(content);

    return 0;
}
