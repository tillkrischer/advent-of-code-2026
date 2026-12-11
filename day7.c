#include <stdio.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef struct {
    long x;
    long y;
} Point;

typedef enum { FROM, AT, BETWEEN } InstructionType;

typedef struct {
    InstructionType type;
    Point p;
    char op1[64];
    char op2[64];
} Instruction;

typedef struct {
    char *key;
    Instruction value;
} InstructionEntry;

static void print_instruction(Instruction instr);
static void parse(FILE *f, InstructionEntry **instructions);
static Point get_position(InstructionEntry *instructions, char *key);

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

    InstructionEntry *instructions = NULL;
    sh_new_strdup(instructions);
    parse(f, &instructions);
    fclose(f);

    // for (long i = 0; i < shlen(instructions); i++) {
    //     printf("%s: ", instructions[i].key);
    //     print_instruction(instructions[i].value);
    //     printf("\n");
    // }

    Point r = get_position(instructions, "SHOVEL");
    printf("%ld,%ld\n", r.x, r.y);

    return 0;
}

static Point get_position(InstructionEntry *instructions, char *key) {
    Instruction instr = shget(instructions, key);
    if (instr.type == AT) {
        return instr.p;
    } else if (instr.type == FROM) {
        Point origin = get_position(instructions, instr.op1);
        return (Point) {
            .x = origin.x + instr.p.x,
            .y = origin.y + instr.p.y,
        };
    } else if (instr.type == BETWEEN) {
        Point a = get_position(instructions, instr.op1);
        Point b = get_position(instructions, instr.op2);
        return (Point) {
            .x = (a.x + b.x) / 2,
            .y = (a.y + b.y) / 2,
        };
    } else {
        assert(false);
    }
}

static void parse(FILE *f, InstructionEntry **instructions) {
    char key[64];
    while (fscanf(f, "%s is", key) == 1) {
        Instruction instr;
        if (fscanf(f, " %ld,%ld from %s", &instr.p.x, &instr.p.y, instr.op1) == 3) {
            instr.type = FROM;
            shput(*instructions, key, instr);
        } else if (fscanf(f, " at %ld,%ld", &instr.p.x, &instr.p.y) == 2) {
            instr.type = AT;
            shput(*instructions, key, instr);
        } else if (fscanf(f, " between %s and %s", instr.op1, instr.op2) == 2) {
            instr.type = BETWEEN;
            shput(*instructions, key, instr);
        } else {
            assert(false);
        }
    }
}

static void print_instruction(Instruction instr) {
    if (instr.type == FROM) {
        printf("from: %s %ld,%ld", instr.op1, instr.p.x, instr.p.y);
    } else if (instr.type == AT) {
        printf("at: %ld,%ld", instr.p.x, instr.p.y);
    } else if (instr.type == BETWEEN) {
        printf("between: %s %s", instr.op1, instr.op2);
    }
}
