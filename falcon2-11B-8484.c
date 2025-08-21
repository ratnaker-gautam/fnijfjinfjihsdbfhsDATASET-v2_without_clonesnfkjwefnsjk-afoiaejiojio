//Falcon2-11B DATASET v1.0 Category: Benchmarking ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
#include <limits.h>

#define NUM_ITERATIONS 1000000

void func1() {
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        int j = 0;
        for (int k = 0; k < 1000; k++) {
            j += k;
        }
    }
}

void func2() {
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        int j = 0;
        for (int k = 0; k < 1000; k++) {
            j += k;
        }
        for (int l = 0; l < 1000; l++) {
            j += l;
        }
        for (int m = 0; m < 1000; m++) {
            j += m;
        }
    }
}

void func3() {
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        int j = 0;
        for (int k = 0; k < 1000; k++) {
            j += k;
        }
        for (int l = 0; l < 1000; l++) {
            j += l;
        }
        for (int m = 0; m < 1000; m++) {
            j += m;
        }
        for (int n = 0; n < 1000; n++) {
            j += n;
        }
    }
}

int main() {
    clock_t start, end;
    start = clock();

    func1();

    end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Function 1 execution time: %f seconds\n", time_taken);

    start = clock();

    func2();

    end = clock();
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Function 2 execution time: %f seconds\n", time_taken);

    start = clock();

    func3();

    end = clock();
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Function 3 execution time: %f seconds\n", time_taken);

    return 0;
}