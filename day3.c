#include <stdio.h>
#include <stdlib.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

static long squares(char **lines, long x, long y);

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

    char **lines = NULL;
    char *p = buffer;
    while (p < buffer + length) {
        arrput(lines, p);
        while (p < buffer + length && *p != '\n')
            p++;
        *p = '\0';
        p++;
    }

    // for (long i = 0; i < arrlen(lines); i++) {
    //     printf("%s\n", lines[i]);
    // }

    long R = arrlen(lines);
    long C = strlen(lines[0]);

    // printf("%ld x %ld", R, C);

    long squares_count = 0;
    for (long i = 0; i < R; i++) {
        for (long j = 0; j < C; j++) {
            if (lines[i][j] == '#') {
                squares_count += squares(lines, i, j);
            }
        }
    }

    printf("%ld\n", squares_count);

    arrfree(lines);
    free(buffer);
    return 0;
}

static long squares(char **lines, long x, long y) {
    long edge = 1;
    long squares = 0;
    long R = arrlen(lines);
    long C = strlen(lines[0]);
    while (x + edge < R && y + edge < C) {
        if (lines[x + edge][y] == '#' && lines[x][y + edge] == '#' &&
            lines[x + edge][y + edge] == '#') {
            squares += 1;
        }
        edge++;
    }
    return squares;
}
