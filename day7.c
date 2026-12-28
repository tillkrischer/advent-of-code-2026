#include <stdio.h>
#include <math.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

#define EPS 1e-9
// Key of the constant column; not a valid id in the input
#define CONST_KEY "="

typedef struct {
    char *key;
    double value;
} DoubleEntry;

typedef struct {
    char *key;
    long value;
} IndexEntry;

static void parse(FILE *f, DoubleEntry ***xeqs, DoubleEntry ***yeqs, IndexEntry **ids);
static void reduce(DoubleEntry **matrix, IndexEntry *ids);
static double read_solution(DoubleEntry **matrix, char* key);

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

    DoubleEntry **xeqs = NULL;
    DoubleEntry **yeqs = NULL;
    IndexEntry *ids = NULL;
    sh_new_strdup(ids);
    parse(f, &xeqs, &yeqs, &ids);
    fclose(f);

    reduce(xeqs, ids);
    reduce(yeqs, ids);
    double x = read_solution(xeqs, "SHOVEL");
    double y = read_solution(yeqs, "SHOVEL");
    printf("%ld,%ld\n", lround(x), lround(y));

    x = read_solution(xeqs, "X");
    y = read_solution(yeqs, "X");
    printf("%ld,%ld\n", lround(x), lround(y));

    for (long i = 0; i < arrlen(xeqs); i++) {
        shfree(xeqs[i]);
        shfree(yeqs[i]);
    }
    arrfree(xeqs);
    arrfree(yeqs);
    shfree(ids);

    return 0;
}

static double read_solution(DoubleEntry **matrix, char* key) {
    for (long i = 0; i < arrlen(matrix); i++) {
       double coeff = shget(matrix[i], key);
       if (fabs(coeff - 1.0) < EPS) {
           return shget(matrix[i], CONST_KEY);
       }
    }
    assert(false);
}

static void reduce(DoubleEntry **matrix, IndexEntry *ids) {
    long rows = arrlen(matrix);
    long cols = shlen(ids);

    long r = 0;
    for (long lead = 0; lead < cols; lead++) {
        if (r >= rows) {
            break;
        }
        long i = r;
        while (i < rows && fabs(shget(matrix[i], ids[lead].key)) <= EPS) {
            i++;
        }
        if (i == rows) {
            continue;
        }
        DoubleEntry *temp = matrix[r];
        matrix[r] = matrix[i];
        matrix[i] = temp;

        double pivot = shget(matrix[r], ids[lead].key);
        for (long j = 0; j < shlen(matrix[r]); j++) {
            matrix[r][j].value /= pivot;
        }

        for (long j = 0; j < rows; j++) {
            if (j != r) {
                double factor = shget(matrix[j], ids[lead].key);
                if (fabs(factor) <= EPS) {
                    continue;
                }
                for (long k = 0; k < shlen(matrix[r]); k++) {
                    double next = shget(matrix[j], matrix[r][k].key) - factor * matrix[r][k].value;
                    shput(matrix[j], matrix[r][k].key, next);
                }

            }
        }

        r++;
    }
}


static void track_id(IndexEntry **ids, char *id) {
    if (shgeti(*ids, id) == -1) {
        shput(*ids, id, shlen(*ids));
    }
}

static void parse(FILE *f, DoubleEntry ***xeqs, DoubleEntry ***yeqs, IndexEntry **ids) {
    char key[64];
    char value[64];
    while (fscanf(f, "%s is %[^\n]", key, value) == 2) {
        track_id(ids, key);

        DoubleEntry *xrow = NULL;
        DoubleEntry *yrow = NULL;
        sh_new_strdup(xrow);
        sh_new_strdup(yrow);
        long x, y;
        char op1[64];
        char op2[64];
        if (sscanf(value, " %ld,%ld from %s", &x, &y, op1) == 3) {
            track_id(ids, op1);
            shput(xrow, key, 1.0);
            shput(xrow, op1, -1.0);
            shput(xrow, CONST_KEY, x);
            shput(yrow, key, 1.0);
            shput(yrow, op1, -1.0);
            shput(yrow, CONST_KEY, y);
        } else if (sscanf(value, " at %ld,%ld", &x, &y) == 2) {
            shput(xrow, key, 1.0);
            shput(xrow, CONST_KEY, x);
            shput(yrow, key, 1.0);
            shput(yrow, CONST_KEY, y);
        } else if (sscanf(value, " between %s and %s", op1, op2) == 2) {
            track_id(ids, op1);
            track_id(ids, op2);
            shput(xrow, key, 1.0);
            shput(xrow, op1, -0.5);
            shput(xrow, op2, -0.5);
            shput(yrow, key, 1.0);
            shput(yrow, op1, -0.5);
            shput(yrow, op2, -0.5);
        } else {
            assert(false);
        }

        arrpush(*xeqs, xrow);
        arrpush(*yeqs, yrow);
    }
    shput(*ids, CONST_KEY, shlen(*ids));
}

