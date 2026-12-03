#include <stdio.h>
#include <stdlib.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef struct {
    long key;
    long value;
} Entry;

typedef struct {
    long part1;
    long part2;
} Result;

static void parse_file(FILE *f, long **nums);
static Result solve(long *nums);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    long *nums = NULL;
    parse_file(f, &nums);
    fclose(f);

    Result result = solve(nums);
    printf("%ld\n", result.part1);
    printf("%ld\n", result.part2);

    arrfree(nums);
    return 0;
}

static int cmp_entry_desc(const void *pa, const void *pb) {
    const Entry *a = pa;
    const Entry *b = pb;
    return b->value - a->value;
}

static Result solve(long* nums) {
    Entry *map = NULL;
    for (long i = 0; i < arrlen(nums); i++) {
        long curr = hmget(map, nums[i]);
        hmput(map, nums[i], curr+1);
    }
    long n = hmlen(map);
    Entry *sorted = NULL;
    for (long i = 0; i < n; i++) {
        arrput(sorted, map[i]);
    }

    qsort(sorted, n, sizeof sorted[0], cmp_entry_desc);
    long part1 = sorted[0].key * sorted[1].key * sorted[2].key;
    long part2 = sorted[n-1].key * sorted[n-2].key * sorted[n-3].key;

    hmfree(map);
    arrfree(sorted);

    return (Result){
        .part1 = part1,
        .part2 = part2,
    };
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
