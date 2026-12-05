#include <stdio.h>
#include <stdlib.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef struct {
    char key;
    long value;
} KVPair;

static void solve_part1(char* line, long length);
static void solve_part2(char* line, long length);

char *pattern = "roygbv";

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");

    size_t capacity = 1024 * 1024;
    char *buffer = malloc(capacity);
    size_t length = fread(buffer, 1, capacity, f);
    fclose(f);


    char *start = buffer;
    while (start < buffer + length) {
        long line_length = 0;
        while (start + line_length < buffer + length &&
               *(start + line_length) != '\n') {
            line_length++;
        }
        solve_part1(start, line_length);
        solve_part2(start, line_length);
        start += line_length + 1;
    }


    free(buffer);
    return 0;
}

static long compute_travel(char *line, long length) {
    long travel = 0;
    for (long i = 0; i < length; i++) {
        travel++;
        while (pattern[travel % 6] != *(line + i)) {
            travel++;
        }
    }
    return travel;
}

static void solve_part1(char *line, long length) {
    long travel = compute_travel(line, length);
    printf("%ld\n", travel);
}


static void solve_part2(char *line, long length) {
    KVPair *counts = NULL;
    for (long i = 0; i < length; i++) {
        long curr = hmget(counts, line[i]);
        hmput(counts, line[i], curr+1);
    }

    char *reorder = malloc(length + 1);
    char c = 'r';
    for (long i = 0; i < length; i++) {
        long pi = 0;
        while (pattern[pi] != c)
            pi++;

        long remaining = hmget(counts, pattern[pi]);
        while (remaining == 0) {
            pi = (pi - 1 + 6) % 6;
            remaining = hmget(counts, pattern[pi]);
        }
        reorder[i] = pattern[pi];
        hmput(counts, pattern[pi], remaining - 1);
        c = pattern[pi];
    }
    reorder[length] = '\0';
    long reorder_travel = compute_travel(reorder, length);
    printf("%ld\n", reorder_travel);

    hmfree(counts);
}
