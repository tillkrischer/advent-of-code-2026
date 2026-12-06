#include <stdio.h>
#include <stdlib.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef struct {
    long x;
    long y;
} Point;

typedef struct {
    long squares;
    long rotated_squares;
} Result;

static Result squares(char **lines, Point p);
static Point rotate(Point p);
static void get_corners(Point p, Point edge, Point out[static 3]);
static bool has_trees(char **lines, Point p, Point edge);
static bool is_in_bounds(Point p, Point edge, Point dims);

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

    long R = arrlen(lines);
    long C = strlen(lines[0]);

    long squares_count = 0;
    long rotated_squares_count = 0;
    for (long i = 0; i < R; i++) {
        for (long j = 0; j < C; j++) {
            if (lines[i][j] == '#') {
                Point p = {.x = i, .y = j};
                Result r = squares(lines, p);
                squares_count += r.squares;
                rotated_squares_count += r.rotated_squares;
            }
        }
    }

    printf("%ld\n", squares_count);
    printf("%ld\n", rotated_squares_count);

    arrfree(lines);
    free(buffer);
    return 0;
}

static Result squares(char **lines, Point p) {
    long squares = 0;
    long rotated_squares = 0;
    Point dimensions = (Point){
        .x = arrlen(lines),
        .y = strlen(lines[0]),
    };
    Point edge = (Point) {
        .x = 1,
        .y = 0,
    };

    while (is_in_bounds(p, edge, dimensions)) {
        while (is_in_bounds(p, edge, dimensions)) {
            if (has_trees(lines, p, edge)) {
                rotated_squares++;
                if (edge.y == 0) {
                    squares++;
                }
            }
            edge.y++;
        }
        edge.x++;
        edge.y = 0;
    }

    return (Result){
        .squares = squares,
        .rotated_squares = rotated_squares,
    };
}

static void get_corners(Point p, Point edge, Point out[static 3]) {
    for (long i = 0; i < 3; i++) {
        p.x += edge.x;
        p.y += edge.y;
        out[i] = (Point){
            .x = p.x,
            .y = p.y,
        };
        edge = rotate(edge);
    }
}

static bool has_trees(char **lines, Point p, Point edge) {
    Point corners[3];
    get_corners(p, edge, corners);
    for (long i = 0; i < 3; i++) {
        long x = corners[i].x;
        long y = corners[i].y;
        if (lines[x][y] != '#') {
            return false;
        }
    }
    return true;
}

static bool is_in_bounds(Point p, Point edge, Point dims) {
    Point corners[3];
    get_corners(p, edge, corners);
    for (long i = 0; i < 3; i++) {
        long x = corners[i].x;
        long y = corners[i].y;
        if (x < 0 || x >= dims.x) {
            return false;
        }
        if (y < 0 || y >= dims.y) {
            return false;
        }
    }
    return true;
}

static Point rotate(Point p) {
    return (Point){
        .x = -1 * p.y,
        .y = p.x,
    };
}
