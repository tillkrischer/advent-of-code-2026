#include <stdio.h>
#include <stdlib.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef struct {
    char *code;
    long length;
} Barcode;

static long find_shortest_instr_length(Barcode b);
static bool instr_possible(Barcode b, long step);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");

    size_t capacity = 1024 * 1024;
    char *buffer = malloc(capacity);
    size_t read_length = fread(buffer, 1, capacity, f);
    fclose(f);

    Barcode *barcodes = NULL;
    char *p = buffer;
    while (p < buffer + read_length) {
        Barcode b = {};
        b.code = p;
        while (p < buffer + read_length && *p != '\n')
            p++;
        b.length = p - b.code;
        arrput(barcodes, b);
        p++;
    }

    long part1 = 0;
    for (long i = 0; i < arrlen(barcodes); i++) {
        part1 += find_shortest_instr_length(barcodes[i]);
    }

    printf("%ld\n", part1);

    long total_length = 0;
    for (long i = 0; i < arrlen(barcodes); i++) {
        total_length += barcodes[i].length;
    }
    Barcode joined_barcode = {
        .code = malloc(total_length),
        .length = total_length,
    };
    long offset = 0;
    for (long i = 0; i < arrlen(barcodes); i++) {
        memcpy(joined_barcode.code + offset, barcodes[i].code, barcodes[i].length);
        offset += barcodes[i].length;
    }

    long part2 = find_shortest_instr_length(joined_barcode);
    printf("%ld\n", part2);

    arrfree(barcodes);
    free(buffer);
    return 0;
}

static long possible_chars(Barcode b, long step, long i) {
    char seen = '?';
    while (i < b.length) {
        char c = b.code[i];
        if (seen == '?' && c != '?') {
            seen = c;
        }
        if (seen != '?' && c != '?' && c != seen) {
            return 0;
        }
        i += step;
    }
    if (seen == '?') {
        return 6;
    }
    return 1;
}

static bool instr_possible(Barcode b, long step) {
    for (long i = 0; i < step; i++) {
        long poss = possible_chars(b, step, i);
        if (poss == 0) {
            return false;
        }
    }
    return true;
}

static long find_shortest_instr_length(Barcode b) {
    long instr_len = 1;
    while (instr_len <= b.length) {
        if (instr_possible(b, instr_len))  {
            return instr_len;
        }
        instr_len++;
    }
    return -1;
}


