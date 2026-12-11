#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>

#include "../common/common.h"

#define BUTTON_CAPACITY 20
#define RESULTS_CAPACITY (1024 * 8)

typedef enum {
    BUTTON_TYPE_APPEND,
    BUTTON_TYPE_MULTIPLY,
    BUTTON_TYPE_DIVIDE,
    BUTTON_TYPE_REPLACE,
    BUTTON_TYPE_OCTAL,
    BUTTON_TYPE_BACKSPACE
} ButtonType ;

typedef struct {
    ButtonType type;
    union {
        int value;

        struct {
            int from;
            int to;
        } replacement;
    };
} Button;

void button_print(Button button) {
    switch (button.type) {
        case BUTTON_TYPE_APPEND: printf("[%d]", button.value); return;
        case BUTTON_TYPE_MULTIPLY: printf("[*%d]", button.value); return;
        case BUTTON_TYPE_DIVIDE: printf("[/%d]", button.value); return;
        case BUTTON_TYPE_REPLACE: printf("[%d->%d]", button.replacement.from, button.replacement.to); return;
        case BUTTON_TYPE_OCTAL: printf("[oct]"); return;
        case BUTTON_TYPE_BACKSPACE: printf("[bksp]"); return;
    };
}

Button parse_button(const char* token) {
    token++; // skip [
    if (strncmp(token, "*", 1) == 0) {
        return (Button){
            .type = BUTTON_TYPE_MULTIPLY,
            .value = *(++token) - '0',
        };
    } else if (strncmp(token, "/", 1) == 0) {
        return (Button){
            .type = BUTTON_TYPE_DIVIDE,
            .value = *(++token) - '0',
        };
    } else if (strncmp(token, "oct", 3) == 0) {
        return (Button){
            .type = BUTTON_TYPE_OCTAL,
        };
    } else if (strncmp(token, "bksp", 4) == 0) {
        return (Button){
            .type = BUTTON_TYPE_BACKSPACE,
        };
    } else {
        int value = *(token++) - '0';
        if (strncmp(token, "->", 2) == 0) {
            token += 2;
            int to = *token - '0';
            return (Button){
                .type = BUTTON_TYPE_REPLACE,
                .replacement = {
                    .from = value,
                    .to = to,
                }
            };
        }
        return (Button){
            .type = BUTTON_TYPE_APPEND,
            .value = value,
        };
    }

    assert(false && "unknown token");
}

int button_process(int value, Button button) {
    switch (button.type) {
        case BUTTON_TYPE_APPEND: return value * 10 + button.value;
        case BUTTON_TYPE_MULTIPLY: return value * button.value;
        case BUTTON_TYPE_DIVIDE: return value / button.value;
        case BUTTON_TYPE_REPLACE:
            {
                char buf[32] = {0};
                int bytes_written = snprintf(buf, 32, "%d", value);
                assert(bytes_written > 0);
                for (int i = 0; i < bytes_written; ++i) {
                    if (buf[i] == button.replacement.from + '0') {
                        buf[i] = button.replacement.to + '0';
                    }
                }
                return atoi(buf);
            };
        case BUTTON_TYPE_OCTAL:
            {
                char buf[32] = {0};
                int bytes_written = snprintf(buf, 32, "%o", value);
                assert(bytes_written > 0);
                return atoi(buf);
            };
        case BUTTON_TYPE_BACKSPACE: return value / 10;
    }

    assert(false && "unreachable");
    return -1;
}

bool results_add(int *results, int *results_len, int new_value) {
    for (int i = 0; i < *results_len; i++) {
        if (results[i] == new_value) return false;
    }
    assert(*results_len < RESULTS_CAPACITY);
    results[*results_len] = new_value;
    (*results_len)++;
    return true;
}

int part1(Button* buttons, int buttons_len) {
    int results[buttons_len + buttons_len * buttons_len + buttons_len * buttons_len * buttons_len];
    int results_len = 0;
    for (int i = 0; i < buttons_len; i++) {
        int value1 = button_process(0, buttons[i]);
        results_add(results, &results_len, value1);
        for (int j = 0; j < buttons_len; j++) {
            int value2 = button_process(value1, buttons[j]);
            results_add(results, &results_len, value2);
            for (int k = 0; k < buttons_len; k++) {
                int value3 = button_process(value2, buttons[k]);
                results_add(results, &results_len, value3);
            }
        }
    }

    int res = 0;

    for (int i = 0; i < results_len; i++) {
        res += results[i];
    }

    return res;
}

void part2_impl(Button *buttons, int buttons_len, int *results, int *results_len, int value) {
    for (int i = 0; i < buttons_len; i++) {
        int new_value = button_process(value, buttons[i]);
        if (new_value > 9999) continue;
        if (results_add(results, results_len, new_value)) {
            part2_impl(buttons, buttons_len, results, results_len, new_value);
        }
    }
}

int part2(Button *buttons, int buttons_len) {
    int results[RESULTS_CAPACITY] = {0};
    int results_len = 0;

    part2_impl(buttons, buttons_len, results, &results_len, 0);

    int res = 0;
    for (int i = 0; i < results_len; i++) {
        res += results[i];
    }

    return res;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    const char* filename = argv[1];
    char* content = NULL;
    size_t filesize = 0;

    if (!read_entire_file(filename, &content, &filesize)) {
        fprintf(stderr, "ERROR: could not read file '%s'\n", filename);
        return 1;
    }

    Button buttons[BUTTON_CAPACITY] = {0};
    int buttons_len = 0;

    char* token = strtok(content, " ");
    while (token != NULL) {
        assert(buttons_len < BUTTON_CAPACITY);
        buttons[buttons_len++] = parse_button(token);
        token = strtok(NULL, " ");
    }

    TIME("Part1", part1(buttons, buttons_len));
    TIME("Part2", part2(buttons, buttons_len));

    return 0;
}
