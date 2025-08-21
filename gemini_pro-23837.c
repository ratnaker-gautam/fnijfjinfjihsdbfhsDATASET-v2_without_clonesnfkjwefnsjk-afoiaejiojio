//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: complex
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GIG 1000
#define MEM 8 /* MB */
#define ITER 10
#define SECS 10

typedef union {
    struct {
        uint32_t t1 : 2;
        uint32_t t2 : 10;
        uint32_t t3 : 10;
        uint32_t t4 : 10;
    } parts;
    uint32_t v;
} my_type_t;

int main() {
    my_type_t *data = (my_type_t *)calloc(GIG * MEM, sizeof(my_type_t));
    if (!data) return 1;

    uint64_t sum, s;
    uint32_t t, i, j, k;
    struct timespec start, end;

    for (t = 0; t < ITER; ++t) {
        s = 0; sum = 0;
        clock_gettime(CLOCK_MONOTONIC, &start);
        for (i = 0; i < GIG * MEM; ++i) {
            s += data[i].v;
            data[i].v = sum + i;
            sum += i;
        }
        clock_gettime(CLOCK_MONOTONIC, &end);
        sum = end.tv_sec - start.tv_sec;
        sum = sum * GIG + (end.tv_nsec - start.tv_nsec) / 1000;
        printf("Iteration %d. Time: %lu ms. Result: %lu\n", t, sum, s);
    }

    k = 0;
    for (i = 0; i < GIG * MEM; ++i) {
        j = data[i].parts.t1;
        k += j;
    }

    return 0;
}