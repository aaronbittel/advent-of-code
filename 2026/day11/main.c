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

typedef struct Expr Expr;

struct Expr {
    char *operand1;
    char *op;
    char *operand2;
    Expr *condition;
};

typedef struct {
    Expr *items;
    size_t capacity;
    size_t count;
} ExprList;

void expr_print(Expr expr) {
    printf("acc = %s %s %s", expr.operand1, expr.op, expr.operand2);
    if (expr.condition != NULL) {
        Expr *cond = expr.condition;
        printf(" if %s %s %s", cond->operand1, cond->op, cond->operand2);
    }
    printf("\n");
}

void exprlist_append(Arena *arena, ExprList *exprlist, Expr expr) {
    if (exprlist->capacity == exprlist->count) {
        assert(SIZE_MAX / 2 >= exprlist->capacity); // overflow check
        size_t cap = exprlist->capacity == 0 ? 16 : exprlist->capacity * 2;
        Expr *items = arena_alloc(arena, cap * sizeof(*exprlist->items));
        if (exprlist->items != NULL) {
            memcpy(items, exprlist->items, exprlist->count*sizeof(*exprlist->items));
        }
        exprlist->items = items;
        exprlist->capacity = cap;
    }
    exprlist->items[exprlist->count++] = expr;
}

int64_t execute(Expr expr, int64_t acc) {
    switch (*(expr.op)) {
        case '+':
            return num_or_acc(expr.operand1, acc) + num_or_acc(expr.operand2, acc);
        case '-':
            return num_or_acc(expr.operand1, acc) - num_or_acc(expr.operand2, acc);
        case '<':
            return num_or_acc(expr.operand1, acc) < num_or_acc(expr.operand2, acc);
        case '>':
            return num_or_acc(expr.operand1, acc) > num_or_acc(expr.operand2, acc);
        default: assert(false && "unreachable");
    }
}

Expr parse_expr(Arena *arena, char *line) {
    Expr expr = {0};

    assert(strcmp(strtok(line, " "), "acc") == 0);
    assert(strcmp(strtok(NULL, " "), "=") == 0);
    expr.operand1 = strtok(NULL, " ");
    expr.op = strtok(NULL, " ");
    expr.operand2 = strtok(NULL, " ");
    char *iftok = strtok(NULL, " ");

    if (iftok == NULL) {
        return expr;
    }

    Expr *condition = arena_alloc(arena, sizeof(*condition));

    assert(strcmp(iftok, "if") == 0);
    condition->operand1 = strtok(NULL, " ");
    condition->op = strtok(NULL, " ");
    condition->operand2 = strtok(NULL, " ");
    condition->condition = NULL;
    expr.condition = condition;

    return expr;
}

int64_t eval_expr(Expr expr, int64_t acc) {
    if (expr.condition != NULL) {
        if (!execute(*expr.condition, acc)) {
            return acc;
        }
    }
    return execute(expr, acc);
}

ExprList parse_exprs(Arena *arena, FILE *stream) {
    char *orig = NULL;
    size_t len = 0;
    ExprList exprlist = {0};
    while (read_line(stream, &orig, &len)) {
        char *line = arena_strdup(arena, orig);
        line[len] = '\0';
        Expr expr = parse_expr(arena, line);
        exprlist_append(arena, &exprlist, expr);
    }
    free(orig);
    return exprlist;
}

int64_t part1(ExprList exprlist, int64_t acc) {
    for (size_t i = 0; i < exprlist.count; ++i) {
        acc = eval_expr(exprlist.items[i], acc);
    }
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

    Arena arena = arena_init(KiB(32));
    ExprList exprlist = parse_exprs(&arena, stream);
    fclose(stream);

    TIME_FMT("%ld", "Part1", part1(exprlist, 2026));
    arena_destroy(&arena);

    return 0;
}
