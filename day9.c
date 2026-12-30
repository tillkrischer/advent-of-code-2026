#include <stdio.h>
#include <string.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef enum { UP, RIGHT, DOWN, LEFT } Dir;

static void parse(FILE *f, char ***lines);
static long fill(char **lines);
static long time_to_print(char **lines);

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

    char **lines = NULL;
    parse(f, &lines);
    fclose(f);

    // for (long i = 0; i < arrlen(lines); i++) {
    //     printf("%s\n", lines[i]);
    // }
    // printf("\n");

    while (fill(lines) > 0) {
        // for (long i = 0; i < arrlen(lines); i++) {
        //     printf("%s\n", lines[i]);
        // }
        // printf("\n");
    }

    long part1 = time_to_print(lines);
    printf("%ld\n", part1);

    // for (long i = 0; i < arrlen(lines); i++) {
    //     printf("%s\n", lines[i]);
    // }

    for (long i = 0; i < arrlen(lines); i++) {
        free(lines[i]);
    }
    arrfree(lines);

    return 0;
}

static long trace_time(char c) {
    switch (c) {
    case '|':
        return 2;
    case '-':
        return 3;
    case 'F':
        return 5;
    case '7':
        return 7;
    case 'L':
        return 11;
    case 'J':
        return 13;
    default:
        return 0;
    }
}

static long time_to_print(char **lines) {
    long cols = strlen(lines[0]);
    long sum = 0;
    for (long i = 0; i < arrlen(lines); i++) {
        for (long j = 0; j < cols; j++) {
            long t = trace_time(lines[i][j]);
            sum += t * (1 + i + 1000 * j);
        }
    }
    return sum;
}

static void check_adj(char **lines, long y, long x, Dir **open, Dir **req) {
    long rows = arrlen(lines);
    long cols = strlen(lines[0]);
    // up
    if (y > 0 && (lines[y - 1][x] == 'F' || lines[y - 1][x] == '7' ||
                  lines[y - 1][x] == '|' || lines[y - 1][x] == '.')) {
        arrpush(*open, UP);
        if (lines[y - 1][x] != '.') {
            arrpush(*req, UP);
        }
    }
    // left
    if (x > 0 && (lines[y][x-1] == 'F' || lines[y][x-1] == 'L' ||
                  lines[y][x-1] == '-' || lines[y][x-1] == '.')) {
        arrpush(*open, LEFT);
        if (lines[y][x-1] != '.') {
            arrpush(*req, LEFT);
        }
    }
    // right
    if (x < cols-1 && (lines[y][x+1] == '7' || lines[y][x+1] == 'J' ||
                  lines[y][x+1] == '-' || lines[y][x+1] == '.')) {
        arrpush(*open, RIGHT);
        if (lines[y][x+1] != '.') {
            arrpush(*req, RIGHT);
        }
    }
    // down
    if (y < rows-1 && (lines[y+1][x] == 'L' || lines[y+1][x] == 'J' ||
                  lines[y+1][x] == '|' || lines[y+1][x] == '.')) {
        arrpush(*open, DOWN);
        if (lines[y+1][x] != '.') {
            arrpush(*req, DOWN);
        }
    }
}

static char get_connector(Dir a, Dir b) {
    if (a == UP && b == LEFT) {
        return 'J';
    }
    if (a == UP && b == RIGHT) {
        return 'L';
    }
    if (a == UP && b == DOWN) {
        return '|';
    }
    if (a == LEFT && b == RIGHT) {
        return '-';
    }
    if (a == LEFT && b == DOWN) {
        return '7';
    }
    if (a == RIGHT && b == DOWN) {
        return 'F';
    }
    assert(false);
}

static long fill(char **lines) {
    long cols = strlen(lines[0]);
    long count = 0;
    for (long i = 0; i < arrlen(lines); i++) {
        for (long j = 0; j < cols; j++) {
            if (lines[i][j] == '.') {
                Dir *open = NULL;
                Dir *req = NULL;
                check_adj(lines, i, j, &open, &req);
                if (arrlen(open) == 2) {
                    char c = get_connector(open[0], open[1]);
                    lines[i][j] = c;
                    count++;
                } else if (arrlen(req) == 2) {
                    char c = get_connector(req[0], req[1]);
                    lines[i][j] = c;
                    count++;
                }
                arrfree(open);
                arrfree(req);
            }
        }
    }
    return count;
}

static void parse(FILE *f, char ***lines) {
    char line[200];
    while (fscanf(f, " %s", line) == 1) {
        arrpush(*lines, strdup(line));
    }
}

