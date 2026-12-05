#include <stdio.h>
#include <stdlib.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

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

    char *pattern = "roygbv";

    char *p = buffer;
    while (p < buffer + length) {
        long travel = 0; 
        while (*p != '\n') {
            travel++;
            while (pattern[travel%6] != *p) {
                travel++;
            }
            p++;
        }
        printf("%ld\n", travel);
        p++;
    }


    free(buffer);
    return 0;
}
