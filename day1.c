#include <stdio.h>
#include <stdlib.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef struct {
    long key;
    long value;
} Entry;

static void parse_file(FILE *f, long **nums);
static long solve(long *nums);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    long *nums = NULL;
    parse_file(f, &nums);
    fclose(f);

    long result = solve(nums);
    printf("%ld\n", result);

    arrfree(nums);
    return 0;
}

static int cmp_entry_desc(const void *pa, const void *pb) {
    const Entry *a = pa;
    const Entry *b = pb;
    return b->value - a->value;
}

static long solve(long* nums) {
    Entry *map = NULL;
    for (long i = 0; i < arrlen(nums); i++) {
        long curr = hmget(map, nums[i]);
        hmput(map, nums[i], curr+1);
    }
    Entry *sorted = NULL;
    for (long i = 0; i < hmlen(map); i++) {
        arrput(sorted, map[i]);
    }
    qsort(sorted, arrlen(sorted), sizeof sorted[0], cmp_entry_desc);
    long result = sorted[0].key * sorted[1].key * sorted[2].key;

    hmfree(map);
    arrfree(sorted);

    return result;
}

static void parse_file(FILE *f, long **nums) {
    size_t capacity = 1024 * 1024;
    char *buffer = malloc(capacity);
    fread(buffer, 1, capacity, f);

    char *p = buffer;
    while (true) {
        char *end;
        long n = strtol(p, &end, 10);
        if (end == p) {
            return;
        }
        arrput(*nums, n);
        p = end;
    }

    free(buffer);
}
