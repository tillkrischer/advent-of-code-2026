#include <ctype.h>
#include <stdio.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef enum { DIGT, MUL, DIV, REPL, OCT, BKSP } ButtonType;

typedef struct {
    ButtonType type;
    long op1;
    long op2;
} Button;

typedef struct {
    long key;
    long value;
} KVPair;

static bool parse_button(char **p, char* end, Button *button);
static long apply_button(long n, Button button);
static long replace_digit(long n, long from, long to);
static long to_octal(long n);
static void try_presses_limited(long n, long remaining, KVPair **seen, Button *buttons);
static void try_presses_unlimited(long n, KVPair **seen, Button *buttons);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");

    size_t capacity = 1024 * 1024;
    char *buffer = malloc(capacity);
    size_t read_length = fread(buffer, 1, capacity, f);
    assert(read_length < capacity);
    fclose(f);

    char *p = buffer;
    Button *buttons = NULL;
    Button b;
    while (parse_button(&p, buffer + read_length, &b)) {
        arrput(buttons, b);
    }

    KVPair *seen = NULL;
    try_presses_limited(0, 3, &seen, buttons);
    long part1 = 0;
    for (long i = 0; i < hmlen(seen); i++) {
        if (seen[i].value == 1) {
            part1 += seen[i].key;
        }
    }
    printf("%ld\n", part1);
    hmfree(seen);

    try_presses_unlimited(0, &seen, buttons);
    long part2 = 0;
    for (long i = 0; i < hmlen(seen); i++) {
        if (seen[i].value == 1) {
            part2 += seen[i].key;
        }
    }
    printf("%ld\n", part2);
    hmfree(seen);

    arrfree(buttons);
    hmfree(seen);
    free(buffer);
    return 0;
}

static void try_presses_limited(long n, long remaining, KVPair **seen, Button *buttons) {
    hmput(*seen, n, 1);
    if (remaining == 0) return;

    for (long i = 0; i < arrlen(buttons); i++) {
        long next = apply_button(n, buttons[i]);
        try_presses_limited(next, remaining-1, seen, buttons);
    }
}

static void try_presses_unlimited(long n, KVPair **seen, Button *buttons) {
    if (hmget(*seen, n) == 1) {
        return;
    }
    hmput(*seen, n, 1);

    for (long i = 0; i < arrlen(buttons); i++) {
        long next = apply_button(n, buttons[i]);
        if (next <= 9999) {
            try_presses_unlimited(next, seen, buttons);
        }
    }
}

static long replace_digit(long n, long from, long to) {
    long result = 0;
    long factor = 1; 
    if (n == 0 && from == 0) {
        return to;
    }
    while (n > 0) {
        long digit = n % 10;
        if (digit == from) {
            digit = to;
        }
        n /= 10;
        result += digit * factor;
        factor *= 10;
    }
    return result;
}

static long to_octal(long n) {
    long result = 0;
    long factor = 1; 
    while (n > 0) {
        long digit = n % 8;
        n /= 8;
        result += digit * factor;
        factor *= 10;
    }
    return result;
}

static long apply_button(long n, Button button) {
    switch (button.type) {
    case DIGT:
        return n * 10 + button.op1;
    case BKSP:
        return n / 10;
    case DIV:
        return n / button.op1;
    case MUL:
        return n * button.op1;
    case REPL:
        return replace_digit(n, button.op1, button.op2);
    case OCT:
        return to_octal(n);
    }
}

static bool parse_button(char **p, char* end, Button *button) {
    while (*p < end && isspace(**p)) {
        (*p)++;
    }
    if (*p >= end) {
        return false;
    }
    if ((*p)[1]  == '*') {
        *button = (Button){
            .type = MUL,
            .op1 = (*p)[2] - '0',
        };
        *p += 4;
    }
    else if ((*p)[1]  == '/') {
        *button = (Button){
            .type = DIV,
            .op1 = (*p)[2] - '0',
        };
        *p += 4;
    }
    else if ((*p)[2]  == '-') {
        *button = (Button){
            .type = REPL,
            .op1 = (*p)[1] - '0',
            .op2 = (*p)[4] - '0',
        };
        *p += 6;
    }
    else if ((*p)[1]  == 'o') {
        *button = (Button){
            .type = OCT,
        };
        *p += 5;
    }
    else if ((*p)[1]  == 'b') {
        *button = (Button){
            .type = BKSP,
        };
        *p += 6;
    }
    else if (isdigit((*p)[1])) {
        *button = (Button){
            .type = DIGT,
            .op1 = (*p)[1] - '0',
        };
        *p += 3;
    } else {
        assert(false);
    }
    return true;
}
