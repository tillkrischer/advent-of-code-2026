#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef struct {
    long key;
    long *value;
} ArrayEntry;

typedef struct {
    long key;
    long value;
} NumberEntry;

static void parse(char *p, ArrayEntry **edges);
static long find_middle(ArrayEntry *edges);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    size_t capacity = 1024 * 1024;
    char *buffer = malloc(capacity);
    size_t read_length = fread(buffer, 1, capacity, f);
    assert(read_length < capacity);
    fclose(f);

    ArrayEntry *edges = NULL;
    parse(buffer, &edges);

    long middle = find_middle(edges);
    printf("%ld\n", middle);
     
    // for (long i = 0; i < hmlen(edges); i++) {
    //     printf("%ld: ", edges[i].key);
    //     for (long j = 0; j < arrlen(edges[i].value); j++) {
    //         printf("%ld,", edges[i].value[j]);
    //     }
    //     printf("\n");
    // }

    for (long i = 0; i < hmlen(edges); i++) {
        arrfree(edges[i].value);
    }
    hmfree(edges);

    free(buffer);
    return 0;
}

static void bfs(ArrayEntry *edges, NumberEntry** dists, long start) {
    hmput(*dists, start, 0);
    long *Q = NULL;
    arrpush(Q, start);
    for (long head = 0; head < arrlen(Q); head++) {
        long curr = Q[head];
        long curr_dist = hmget(*dists, curr);
        long *curr_nbhs = hmget(edges, curr);
        for (long i = 0; i < arrlen(curr_nbhs); i++) {
            long nbh = curr_nbhs[i];
            long nbh_dist = hmget(*dists, nbh);
            if (nbh_dist == 0) {
                hmput(*dists, nbh, curr_dist+1);
                arrpush(Q, nbh);
            }
        }
    }
    arrfree(Q);
}

static bool is_equidistant(NumberEntry *dists[4], long node) {
    long dist = hmget(dists[0], node);
    long prev;
    for (long i = 1; i < 4; i++) {
        prev = dist;
        dist = hmget(dists[i], node);
        if (prev != dist) {
            return false;
        }
    }
    return true;
}

static long find_middle(ArrayEntry *edges) {
    NumberEntry *dists[4] = {NULL, NULL, NULL, NULL};

    long corner = 0;
    for (long i = 0; i < hmlen(edges); i++) {
        if (arrlen(edges[i].value) == 2) {
            bfs(edges, dists + corner, edges[i].key);
            corner++;
        }
    }

    // for (long i = 0; i < 4; i++) {
    //     printf("%ld: \n", i);
    //     for (long j = 0; j < hmlen(dists[i]); j++) {
    //         printf("%ld: %ld\n", dists[i][j].key, dists[i][j].value);
    //     }
    // }


    long middle = 0;
    for (long i = 0; i < hmlen(edges); i++) {
        long node = edges[i].key;
        if (is_equidistant(dists, node)) {
            middle = node;
            break;
        }
    }

    for (long i = 0; i < 4; i++ ) {
        hmfree(dists[i]);
    }
    return middle;
}

static void add_edge(ArrayEntry **edges, long from, long to) {
    long *from_array = hmget(*edges, from);
    long *to_array = hmget(*edges, to);
    arrpush(from_array, to);
    arrpush(to_array, from);
    hmput(*edges, from, from_array);
    hmput(*edges, to, to_array);
}

static bool parse_line(char **p, ArrayEntry **edges) {
    char *s = *p;
    char *end;
    long from = strtol(s, &end, 10);
    if (s == end) {
        return false;
    }
    s = end;
    if (*s != '-') {
        return false;
    }
    do {
        s++;
        long to = strtol(s, &end, 10);
        if (s == end) {
            return false;
        }
        s = end;
        add_edge(edges, from, to);
    } while (*s == ',');
    if (*s != '\n') {
        return false;
    }
    s++;
    *p = s;
    return true;
}

static void parse(char *p, ArrayEntry **edges) {
    while(parse_line(&p, edges));
} 
