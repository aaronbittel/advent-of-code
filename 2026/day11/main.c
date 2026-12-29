#include <errno.h>
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "../common/common.h"

int64_t num_or_acc(const char *tok, int64_t acc) {
    if (strcmp(tok, "acc") == 0) {
        return acc;
    }
    return strtoll(tok, NULL, 10);
}

int64_t execute(char *operand1, char *op, char *operand2, int64_t acc) {
    switch (*op) {
        case '+':
            return num_or_acc(operand1, acc) + num_or_acc(operand2, acc);
        case '-':
            return num_or_acc(operand1, acc) - num_or_acc(operand2, acc);
        default: assert(false && "unreachable");
    }
}

bool check(char *operand1, char *op, char *operand2, int64_t acc) {
    switch (*op) {
        case '<':
            return num_or_acc(operand1, acc) < num_or_acc(operand2, acc);
        case '>':
            return num_or_acc(operand1, acc) > num_or_acc(operand2, acc);
        default: assert(false && "unreachable");
    }
}

int64_t part1(FILE *stream) {
    int64_t acc = 2026;
    char *line = NULL;
    size_t len = 0;
    while (read_line(stream, &line, &len)) {
        line[len] = '\0';
        assert(strcmp(strtok(line, " "), "acc") == 0);
        assert(strcmp(strtok(NULL, " "), "=") == 0);
        char *operand1 = strtok(NULL, " ");
        char *op = strtok(NULL, " ");
        char *operand2 = strtok(NULL, " ");
        char *iftok = strtok(NULL, " ");
        if (iftok == NULL) {
            acc = execute(operand1, op, operand2, acc);
            continue;
        }
        assert(strcmp(iftok, "if") == 0);
        char *ifoperand1 = strtok(NULL, " ");
        char *ifop = strtok(NULL, " ");
        char *ifoperand2 = strtok(NULL, " ");
        if (check(ifoperand1, ifop, ifoperand2, acc)) {
            acc = execute(operand1, op, operand2, acc);
        }
    }
    free(line);
    return acc;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];
    FILE *stream = fopen(filename, "r");
    if (stream == NULL) {
        fprintf(stderr, "ERROR: reading file '%s': %s\n", filename, strerror(errno));
        return 1;
    }

    TIME_FMT("%ld", "Part1", part1(stream));

    fclose(stream);
    return 0;
}
