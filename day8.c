#include <stdio.h>
#include <string.h>
#include <math.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

static void parse(FILE *f, char *seed, long *start, long *length);
static char* get_password(char *seed, long start, long length);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (!f) {
        perror(argv[1]);
        return 1;
    }

    char seed[64];
    long start;
    long length;
    parse(f, seed, &start, &length);
    fclose(f);

    char *part1 = get_password(seed, start, length);
    printf("%s\n", part1);
    char *part2 = get_password(seed, start + 100000000000000, length);
    printf("%s\n", part2);

    free(part1);
    free(part2);
    return 0;
}

static char get_char_at(char *seed, long i) {
    long seedlen = strlen(seed);
    if (i < seedlen) {
        return seed[i];
    }
    long n = i - seedlen + 1;
    long x = ceil(-0.5 + sqrt(0.25 + 2 * n));
    long d = i - seedlen - (x - 1) * x * 0.5;
    long j = 2 * x - d - 2;
    return get_char_at(seed, j);
}

static char* get_password(char *seed, long start, long length) {
    char *s = calloc(length+1, sizeof(char));
    for (long i = 0; i < length; i++) {
        s[i] = get_char_at(seed, i+start-1);
    }
    return s;
}

static void parse(FILE *f, char *seed, long *start, long *length) {
    assert(fscanf(f, "Seed: %s", seed) == 1);
    assert(fscanf(f, " Password start: %ld", start) == 1);
    assert(fscanf(f, " Password length: %ld", length) == 1);
}

