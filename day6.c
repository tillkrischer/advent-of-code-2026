#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef struct {
    long key;
    long *value;
} ArrayEntry;

typedef struct {
    long key;
    long value;
} NumberEntry;

typedef struct {
    long x;
    long y;
} Point;

typedef struct {
    long key;
    Point value;
} PointEntry;

typedef struct {
    long key;
    bool value;
} BoolEntry;

static void parse(char *p, ArrayEntry **edges);
static void build_grid(ArrayEntry *edges, long ***grid);
static long find_middle(long **grid);
static Point align(long **grid);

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

    ArrayEntry *edges = NULL;
    parse(buffer, &edges);

    long **grid = NULL;
    build_grid(edges, &grid);

    long middle = find_middle(grid);
    printf("%ld\n", middle);

    Point control_point = align(grid);
    printf("%ld,%ld\n", control_point.x, control_point.y);

    for (long i = 0; i < hmlen(edges); i++) {
        arrfree(edges[i].value);
    }
    hmfree(edges);
    for (long i = 0; i < arrlen(grid); i++) {
        arrfree(grid[i]);
    }
    arrfree(grid);

    free(buffer);
    return 0;
}

static void rotate(long **grid) {
    long n = arrlen(grid);
    long **temp = NULL;
    for (long i = 0; i < n; i++) {
        long *row = NULL;
        for (long j = 0; j < n; j++) {
            arrpush(row, grid[j][n - i - 1]);
        }
        arrpush(temp, row);
    }
    for (long i = 0; i < n; i++) {
        for (long j = 0; j < n; j++) {
            grid[i][j] = temp[i][j];
        }
    }
    for (long i = 0; i < n; i++) {
        arrfree(temp[i]);
    }
    arrfree(temp);
}

static void flip(long **grid) {
    long n = arrlen(*grid);
    for (long i = 0; i < n; i++) {
        for (long j = 0; j < n / 2; j++) {
            long temp = grid[i][j];
            grid[i][j] = grid[i][n - j - 1];
            grid[i][n - j - 1] = temp;
        }
    }
}

static bool check_grid(long **grid, Point *control) {
    // long control_node = 7;
    // Point anchors[3] = {
    //     {11, 20},
    //     {10, 22},
    //     {12, 20},
    // };
    long control_node = 2026;
    Point anchors[3] = {
        {47, 30},
        {29, 59},
        {56, 35},
    };
    Point deltas[3];
    for (long i = 0; i < arrlen(grid); i++) {
        for (long j = 0; j < arrlen(grid[0]); j++) {
            long n = grid[i][j];
            if (n == 1 || n == 2 || n == 3) {
                long dx = anchors[n - 1].x - i;
                long dy = anchors[n - 1].y - j;
                deltas[n - 1] = (Point){.x = dx, .y = dy};
            }
            if (n == control_node) {
                control->x = i;
                control->y = j;
            }
        }
    }
    if (deltas[0].x == deltas[1].x && deltas[1].x == deltas[2].x &&
        deltas[0].y == deltas[1].y && deltas[1].y == deltas[2].y) {
        control->x += deltas[0].x;
        control->y += deltas[0].y;
        return true;
    }
    return false;
}


static Point align(long **grid) {
    for (long i = 0; i < 2; i++) {
        for (long j = 0; j < 4; j++) {
            Point control;
            if(check_grid(grid, &control)) {
                return control;
            }

            rotate(grid);
        }
        flip(grid);
    }
    assert(false);
}

static long find_middle(long **grid) {
    long x = arrlen(grid) / 2;
    long y = arrlen(grid[0]) / 2;
    return grid[x][y];
}

static long get_border_nbh(ArrayEntry *edges, BoolEntry *seen, long node) {
    long *nbhs = hmget(edges, node);
    for (long i = 0; i < arrlen(nbhs); i++) {
        long nbh = nbhs[i];
        long *nbh_edges = hmget(edges, nbh);
        if (hmgeti(seen, nbh) == -1 && arrlen(nbh_edges) < 4) {
            return nbh;
        }
    }
    assert(false);
    return 0;
}

static void get_first_row(ArrayEntry *edges, BoolEntry **seen, long ***grid) {
    long corner = 0;
    for (long i = 0; i < hmlen(edges); i++) {
        if (arrlen(edges[i].value) == 2) {
            corner = edges[i].key;
            break;
        }
    }
    assert(corner != 0);
    long *first_row = NULL;
    long curr = corner;
    do {
        arrpush(first_row, curr);
        hmput(*seen, curr, true);
        curr = get_border_nbh(edges, *seen, curr);
    } while (arrlen(hmget(edges, curr)) > 2);
    arrpush(first_row, curr);
    hmput(*seen, curr, true);
    arrpush(*grid, first_row);
}

static void get_next_row(ArrayEntry *edges, BoolEntry **seen, long ***grid) {
    long *prev_row = (*grid)[arrlen(*grid)-1];
    long *row = NULL;
    for (long i = 0; i < arrlen(prev_row); i++) {
        long *nbhs = hmget(edges, prev_row[i]);
        for (long j = 0; j < arrlen(nbhs); j++) {
            long nbh = nbhs[j];
            if (!hmget(*seen, nbh)) {
                arrpush(row, nbh);
                hmput(*seen, nbh, true);
            }
        }
    }
    arrpush(*grid, row);
}

static void build_grid(ArrayEntry *edges, long ***grid) {
    BoolEntry *seen = NULL;
    get_first_row(edges, &seen, grid);
    while (hmlen(seen) < hmlen(edges)) {
        get_next_row(edges, &seen, grid);
    }
}

static void add_edge(ArrayEntry **edges, long from, long to) {
    long *from_array = hmget(*edges, from);
    long *to_array = hmget(*edges, to);
    arrpush(from_array, to);
    arrpush(to_array, from);
    hmput(*edges, from, from_array);
    hmput(*edges, to, to_array);
}

static bool parse_line(char **p, ArrayEntry **edges) {
    char *s = *p;
    char *end;
    long from = strtol(s, &end, 10);
    if (s == end) {
        return false;
    }
    s = end;
    if (*s != '-') {
        return false;
    }
    do {
        s++;
        long to = strtol(s, &end, 10);
        if (s == end) {
            return false;
        }
        s = end;
        add_edge(edges, from, to);
    } while (*s == ',');
    if (*s != '\n') {
        return false;
    }
    s++;
    *p = s;
    return true;
}

static void parse(char *p, ArrayEntry **edges) {
    while (parse_line(&p, edges))
        ;
}
