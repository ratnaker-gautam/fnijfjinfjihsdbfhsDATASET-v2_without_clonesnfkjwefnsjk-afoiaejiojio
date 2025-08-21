//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <inttypes.h>

#define N 10000

void bench_op1(void) {
    int i, j, k;
    uint64_t start, end;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            for (k = 0; k < N; k++) {
                start = clock();
                // Do some arbitrary operation
                for (int l = 0; l < N; l++) {
                    l *= 2;
                }
                end = clock();
                printf("Operation 1 took %llu nanoseconds\n", end - start);
            }
        }
    }
}

void bench_op2(void) {
    int i, j, k;
    uint64_t start, end;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            for (k = 0; k < N; k++) {
                start = clock();
                // Do some other arbitrary operation
                for (int l = 0; l < N; l++) {
                    l *= 3;
                }
                end = clock();
                printf("Operation 2 took %llu nanoseconds\n", end - start);
            }
        }
    }
}

int main(void) {
    clock_t start, end;

    bench_op1();
    bench_op2();

    start = clock();
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                // Do nothing
            }
        }
    }
    end = clock();
    printf("Doing nothing took %llu nanoseconds\n", end - start);

    return 0;
}