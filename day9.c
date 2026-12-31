#include <stdio.h>
#include <string.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef enum { UP, LEFT, RIGHT, DOWN } Dir;
typedef struct {
    long x;
    long y;
} Point;
typedef struct {
    Dir a;
    Dir b;
} Comb;
typedef struct {
    char **lines;
    long rows;
    long cols;
    long unobstr;
} Grid;
typedef struct {
    char *key;
    long value;
} IndexEntry;

static void parse(FILE *f, Grid *grid);
static bool fill2(Grid grid);
static long time_to_print(char **lines);
static void get_combs(Dir *dirs, Comb **combs);
static bool is_partial_cycle(Grid grid, Point start);
static void fill_unambigs(Grid grid, Point **points);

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

    Grid grid;
    parse(f, &grid);
    fclose(f);


    Point *points = NULL;
    fill_unambigs(grid, &points);
    long part1 = time_to_print(grid.lines);
    printf("%ld\n", part1);

    fill2(grid);
    long part2 = time_to_print(grid.lines);
    printf("%ld\n", part2);

    for (long i = 0; i < arrlen(grid.lines); i++) {
        free(grid.lines[i]);
    }
    arrfree(grid.lines);
    arrfree(points);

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

static void get_combs(Dir *dirs, Comb **combs) {
    for (long i = 0; i < arrlen(dirs); i++) {
        for (long j = i + 1; j < arrlen(dirs); j++) {
            arrpush(*combs, ((Comb){dirs[i], dirs[j]}));
        }
    }
}

static bool is_partial_cycle(Grid grid, Point start) {
    bool is_cycle = false;
    IndexEntry *seen = NULL; 
    sh_new_strdup(seen);
    Point p = start;
    char startkey[10];
    sprintf(startkey, "%ld,%ld", start.y, start.x);
    shput(seen, startkey, 1);
    while (true) {
        Point opt1, opt2;
        switch(grid.lines[p.y][p.x]) {
            case '|':
                opt1 = (Point){.y=p.y-1,.x=p.x};
                opt2 = (Point){.y=p.y+1,.x=p.x};
                break;
            case '-':
                opt1 = (Point){.y=p.y,.x=p.x-1};
                opt2 = (Point){.y=p.y,.x=p.x+1};
                break;
            case 'F':
                opt1 = (Point){.y=p.y+1,.x=p.x};
                opt2 = (Point){.y=p.y,.x=p.x+1};
                break;
            case 'L':
                opt1 = (Point){.y=p.y-1,.x=p.x};
                opt2 = (Point){.y=p.y,.x=p.x+1};
                break;
            case 'J':
                opt1 = (Point){.y=p.y-1,.x=p.x};
                opt2 = (Point){.y=p.y,.x=p.x-1};
                break;
            case '7':
                opt1 = (Point){.y=p.y+1,.x=p.x};
                opt2 = (Point){.y=p.y,.x=p.x-1};
                break;
        }
        if (grid.lines[opt1.y][opt1.x] == '.' || grid.lines[opt2.y][opt2.x] == '.') {
            goto measure;
        }
        char opt1key[10], opt2key[10];
        sprintf(opt1key, "%ld,%ld", opt1.y, opt1.x);
        sprintf(opt2key, "%ld,%ld", opt2.y, opt2.x);
        if (shgeti(seen, opt1key) == -1) {
            p = opt1;
            shput(seen, opt1key, 1);
        } else if (shgeti(seen, opt2key) == -1) {
            p = opt2;
            shput(seen, opt2key, 1);
        } else {
            is_cycle = true;
            goto measure;
        }
    }


measure:
    bool result = false;
    if (!is_cycle) {
        goto cleanup;
    }

    result = shlen(seen) != grid.unobstr;

cleanup:
    shfree(seen);
    return result;
}

static void get_options(Grid grid, Point p, char **options) {
    Dir *open = NULL;
    Dir *req = NULL;
    Comb *combs = NULL;
    check_adj(grid.lines, p.y, p.x, &open, &req);

    if (arrlen(open) < 2 || arrlen(req) > 2) {
        goto cleanup;
    }
    
    get_combs(open, &combs);
    for (long i = 0; i < arrlen(combs); i++) {
        bool has_required = true;
        for (long j = 0; j < arrlen(req); j++) {
            if (combs[i].a != req[j] && combs[i].b != req[j])  {
                has_required = false;
            }
        }
        if (has_required) {
            char c = get_connector(combs[i].a, combs[i].b);

            grid.lines[p.y][p.x] = c;
            if (!is_partial_cycle(grid, p)) {
                arrpush(*options, c);
            }
            grid.lines[p.y][p.x] = '.';
        }
    }

cleanup:
    arrfree(combs);
    arrfree(open);
    arrfree(req);
}

static void fill_unambigs(Grid grid, Point **points) {
    bool changed = true;
    while (changed) {
        changed = false;
        for (long i = 0; i < grid.rows; i++) {
            for (long j = 0; j < grid.cols; j++) {
                if (grid.lines[i][j] == '.') {
                    char *options = NULL;
                    Point p = {.x = j, .y = i};
                    get_options(grid, p, &options);
                    if (arrlen(options) == 1) {
                        arrpush(*points, p);
                        grid.lines[i][j] = options[0];
                        changed = true;
                    }
                    arrfree(options);
                }
            }
        }
    }
}


static bool fill2(Grid grid) {
    bool result = false;
    char *options = NULL;
    Point *points = NULL;
    fill_unambigs(grid, &points);

    long y, x;
    for (y = 0; y < grid.rows; y++) {
        for (x = 0; x < grid.cols; x++) {
            if (grid.lines[y][x] == '.') {
                break;
            }
        }
        if (grid.lines[y][x] == '.') {
            break;
        }
    }

    if (y == grid.rows && x == grid.cols) {
        result = true;
        goto cleanup;
    }

    get_options(grid, (Point){.x = x, .y = y}, &options);

    for (long i = 0; i < arrlen(options); i++) {
        grid.lines[y][x] = options[i];
        if (fill2(grid)) {
            result = true;
            goto cleanup;
        }
    }
    grid.lines[y][x] = '.';

    for (long i = 0; i < arrlen(points); i++) {
        grid.lines[points[i].y][points[i].x] = '.';
    }

cleanup:
    arrfree(options);
    arrfree(points);
    return result;
}

static void parse(FILE *f, Grid *grid) {
    char line[200];
    grid->lines = NULL;
    while (fscanf(f, " %s", line) == 1) {
        arrpush(grid->lines, strdup(line));
    }
    grid->rows = arrlen(grid->lines);
    grid->cols = strlen(grid->lines[0]);
    grid->unobstr = 0;

    for (long i = 0; i < grid->rows; i++) {
        for (long j = 0; j < grid->cols; j++) {
            if (grid->lines[i][j] != '#') {
                grid->unobstr++;
            }
        }
    }
}

