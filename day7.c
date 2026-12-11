#include <stdio.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef struct {
    long x;
    long y;
} Point;

typedef enum { FROM, AT, BETWEEN, CONT } InstructionType;

typedef struct {
    InstructionType type;
    Point p;
    char op1[64];
    char op2[64];
} Instruction;

typedef struct {
    char *key;
    Instruction *value;
} InstructionEntry;

typedef struct {
    char *key;
    bool value;
} BoolEntry;

static void print_instruction(Instruction instr);
static void parse(FILE *f, InstructionEntry **instructions);
static bool get_position(InstructionEntry *instructions_map, char *key, Point *p, BoolEntry **seen);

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

    InstructionEntry *instructions_map = NULL;
    sh_new_strdup(instructions_map);
    parse(f, &instructions_map);
    fclose(f);

    // for (long i = 0; i < shlen(instructions_map); i++) {
    //     printf("%s:\n", instructions_map[i].key);
    //     for (long j = 0; j < arrlen(instructions_map[i].value); j++) {
    //         print_instruction(instructions_map[i].value[j]);
    //     }
    // }

    BoolEntry *seen = NULL;
    sh_new_strdup(seen);
    Point r;
    if (!get_position(instructions_map, "SHOVEL", &r, &seen)) {
        printf("shovel not found\n");
        return 1;
    }
    printf("%ld,%ld\n", r.x, r.y);

    shfree(seen);
    sh_new_strdup(seen);
    if (!get_position(instructions_map, "X", &r, &seen)) {
        printf("x not found\n");
        return 1;
    }
    printf("%ld,%ld\n", r.x, r.y);

    return 0;
}

static bool get_position(InstructionEntry *instructions_map, char *key,
                         Point *p, BoolEntry **seen) {
    printf("get_position %s\n", key);
    shput(*seen, key, true);
    Instruction *instructions = shget(instructions_map, key);
    bool result = false;
    for (long i = 0; i < arrlen(instructions); i++) {
        Instruction instr = instructions[i];
        if (instr.type == AT) {
            *p = instr.p;
            result = true;
            goto cleanup;
        } else if (instr.type == FROM) {
            Point origin;
            if (shget(*seen, instr.op1) ||
                !get_position(instructions_map, instr.op1, &origin, seen)) {
                continue;
            }
            *p = (Point){
                .x = origin.x + instr.p.x,
                .y = origin.y + instr.p.y,
            };
            result = true;
            goto cleanup;
        } else if (instr.type == BETWEEN) {
            Point a, b;
            if (shget(*seen, instr.op1) ||
                !get_position(instructions_map, instr.op1, &a, seen)) {
                continue;
            }
            if (shget(*seen, instr.op2) ||
                !get_position(instructions_map, instr.op2, &b, seen)) {
                continue;
            }
            *p = (Point){
                .x = (a.x + b.x) / 2,
                .y = (a.y + b.y) / 2,
            };
            result = true;
            goto cleanup;
        } else if (instr.type == CONT) {
            Point a, b;
            if (shget(*seen, instr.op1) ||
                !get_position(instructions_map, instr.op1, &a, seen)) {
                continue;
            }
            if (shget(*seen, instr.op2) ||
                !get_position(instructions_map, instr.op2, &b, seen)) {
                continue;
            }
            long dx = b.x - a.x;
            long dy = b.y - a.y;
            *p = (Point){
                .x = b.x + dx,
                .y = b.y + dy,
            };
            result = true;
            goto cleanup;
        } else {
            assert(false);
        }
    }

cleanup:
    shput(*seen, key, false);
    return result;
}

static void add_at_instr(InstructionEntry **instructions_map, char* key, long x, long y) {
    Instruction *instructions = shget(*instructions_map, key);
    Instruction i = {
        .type = AT,
        .p = {
            .x = x,
            .y = y,
        },
    };
    arrpush(instructions, i);
    shput(*instructions_map, key, instructions);
}

static void add_from_instr(InstructionEntry **instructions_map, char* key, long x, long y, char op1[64]) {
    Instruction *instructions = shget(*instructions_map, key);
    Instruction i = {
        .type = FROM,
        .p = {
            .x = x,
            .y = y,
        },
    };
    memcpy(i.op1, op1, 64);
    arrpush(instructions, i);
    shput(*instructions_map, key, instructions);
}

static void add_between_instr(InstructionEntry **instructions_map, char* key, char op1[64], char op2[64]) {
    Instruction *instructions = shget(*instructions_map, key);
    Instruction i = {
        .type = BETWEEN,
    };
    memcpy(i.op1, op1, 64);
    memcpy(i.op2, op2, 64);
    arrpush(instructions, i);
    shput(*instructions_map, key, instructions);
}


static void add_cont_instr(InstructionEntry **instructions_map, char* key, char op1[64], char op2[64]) {
    Instruction *instructions = shget(*instructions_map, key);
    Instruction i = {
        .type = CONT,
    };
    memcpy(i.op1, op1, 64);
    memcpy(i.op2, op2, 64);
    arrpush(instructions, i);
    shput(*instructions_map, key, instructions);
}

static void parse(FILE *f, InstructionEntry **instructions_map) {
    char key[64];
    while (fscanf(f, "%s is", key) == 1) {
        long x, y;
        char op1[64];
        char op2[64];

        if (fscanf(f, " %ld,%ld from %s", &x, &y, op1) == 3) {
            add_from_instr(instructions_map, key, x, y, op1);
            add_from_instr(instructions_map, op1, -x, -y, key);
        } else if (fscanf(f, " at %ld,%ld", &x, &y) == 2) {
            add_at_instr(instructions_map, key, x, y);
        } else if (fscanf(f, " between %s and %s", op1, op2) == 2) {
            add_between_instr(instructions_map, key, op1, op2);
            add_cont_instr(instructions_map, op1, op2, key);
            add_cont_instr(instructions_map, op2, op1, key);
        } else {
            assert(false);
        }
    }
}

static void print_instruction(Instruction instr) {
    printf("\t");
    if (instr.type == FROM) {
        printf("from: %s %ld,%ld", instr.op1, instr.p.x, instr.p.y);
    } else if (instr.type == AT) {
        printf("at: %ld,%ld", instr.p.x, instr.p.y);
    } else if (instr.type == BETWEEN) {
        printf("between: %s %s", instr.op1, instr.op2);
    }
    printf("\n");
}
