//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LEN 1024
#define MAX_ITERATIONS 100000

void bench_op1(void) {
    char str1[MAX_STRING_LEN];
    char str2[MAX_STRING_LEN];
    int i;

    for (i = 0; i < MAX_ITERATIONS; i++) {
        snprintf(str1, MAX_STRING_LEN, "Hello, world!");
        strcpy(str2, str1);
    }
}

void bench_op2(void) {
    char str1[MAX_STRING_LEN];
    char str2[MAX_STRING_LEN];
    int i;

    for (i = 0; i < MAX_ITERATIONS; i++) {
        strcpy(str1, "Hello, world!");
        strcpy(str2, str1);
    }
}

void bench_op3(void) {
    char str1[MAX_STRING_LEN];
    char str2[MAX_STRING_LEN];
    int i;

    for (i = 0; i < MAX_ITERATIONS; i++) {
        memset(str1, 'A', MAX_STRING_LEN);
        strcpy(str2, str1);
    }
}

int main(void) {
    clock_t start, end;
    double elapsed_time;

    srand(time(NULL));

    start = clock();
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        bench_op1();
    }
    end = clock();
    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Benchmark 1: %f seconds\n", elapsed_time);

    start = clock();
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        bench_op2();
    }
    end = clock();
    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Benchmark 2: %f seconds\n", elapsed_time);

    start = clock();
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        bench_op3();
    }
    end = clock();
    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Benchmark 3: %f seconds\n", elapsed_time);

    return 0;
}