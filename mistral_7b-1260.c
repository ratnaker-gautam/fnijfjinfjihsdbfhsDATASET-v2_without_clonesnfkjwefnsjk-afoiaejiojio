//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_RUNS 10
#define MAX_NUM 10000

typedef struct {
    int num;
    double time;
} Result;

void factorial(int n, int *result);

int main() {
    Result results[NUM_RUNS];
    int i, n;
    double total_time = 0.0;

    printf("Calculating factorial of %d using recursion...\n", MAX_NUM);

    for (i = 0; i < NUM_RUNS; i++) {
        clock_t start = clock();
        n = MAX_NUM;
        int res;
        Result temp;

        factorial(n, &res);

        clock_t end = clock();
        temp.num = n;
        temp.time = (end - start) / (double) CLOCKS_PER_SEC;
        results[i] = temp;

        total_time += temp.time;
    }

    printf("Average time to calculate factorial of %d: %.16f seconds\n", MAX_NUM, total_time / NUM_RUNS);

    for (i = 0; i < NUM_RUNS; i++) {
        printf("Run %d: Number = %d, Time = %.16f seconds\n", i + 1, results[i].num, results[i].time);
    }

    return 0;
}

void factorial(int n, int *result) {
    if (n > 1) {
        factorial(n - 1, result);
        *result = n * (*result);
    } else {
        *result = 1;
    }
}