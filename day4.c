#include <stdio.h>
#include <stdlib.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef struct {
    char *code;
    long length;
} Barcode;

static Barcode appended_barcode(Barcode b, char next);
static bool is_valid_instruction(Barcode b, Barcode instr);
static long find_shortest_instr_length(Barcode b);

const char *colors = "roygbv";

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

    long sum = 0;
    for (long i = 0; i < arrlen(barcodes); i++) {
        sum += find_shortest_instr_length(barcodes[i]);
    }

    printf("%ld\n", sum);

    arrfree(barcodes);
    free(buffer);
    return 0;
}


static long find_shortest_instr_length(Barcode b) {
    long shortest_instr = -1; 
    Barcode *Q = NULL;
    Barcode start = {
        .code = malloc(0),
        .length = 0,
    };
    arrput(Q, start);
    for (long head = 0; head < arrlen(Q); head++) {
        Barcode curr = Q[head];
        long i = curr.length;
        if (i > 0) {
            if (is_valid_instruction(b, curr)) {
                shortest_instr = i;
                break;
            }
        }
        if (i < b.length) {
            if (b.code[i] == '?') {
                for (long j = 0; j < 6; j++) {
                    Barcode next = appended_barcode(curr, colors[j]);
                    arrput(Q, next);
                }
            } else {
                Barcode next = appended_barcode(curr, b.code[i]);
                arrput(Q, next);
            }
        }
    }
    for (long i = 0; i < arrlen(Q); i++) {
        free(Q[i].code);
    }
    arrfree(Q);

    return shortest_instr;
}

static bool is_valid_instruction(Barcode b, Barcode instr) {
    for (long i = 0; i < b.length; i++) {
        if (b.code[i] != '?' && b.code[i] != instr.code[i % instr.length]) {
            return false;
        }
    }
    return true;
}

static Barcode appended_barcode(Barcode b, char next) {
    char *code = malloc(b.length + 1);
    memcpy(code, b.code, b.length);
    code[b.length] = next;
    return (Barcode){
        .code =  code,
        .length = b.length + 1,
    };
}


