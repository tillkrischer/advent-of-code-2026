#include <stdio.h>
#include <string.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

static void parse(FILE *f, char *seed, long *start, long *length);
static void get_password(char *seed, long start, long length);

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

    get_password(seed, start, length);

    return 0;
}

static void get_password(char *seed, long start, long length) {
    char *extended = calloc(start + length, sizeof(char));
    strcpy(extended, seed);
    long i = strlen(seed);
    long step = 1;
    while (i < start + length - 1) {
        for (long j = 2 * step - 2; j >= step - 1 && i < start + length - 1; j--) {
            extended[i++] = extended[j];
        }
        step++;
    }

    printf("%s\n", extended + start - 1);
    free(extended);
}


static void parse(FILE *f, char *seed, long *start, long *length) {
    assert(fscanf(f, "Seed: %s", seed) == 1);
    assert(fscanf(f, " Password start: %ld", start) == 1);
    assert(fscanf(f, " Password length: %ld", length) == 1);
}

