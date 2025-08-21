//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STRLEN 1024
#define BENCHMARK_ITERATIONS 10000

void bench_hello(void) {
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        printf("Hello, world!\n");
    }
}

void bench_strings(void) {
    char str[MAX_STRLEN];
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        snprintf(str, MAX_STRLEN, "This is a %d-character string", i);
        printf("%s\n", str);
    }
}

void bench_array(void) {
    int arr[10];
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        for (int j = 0; j < 10; j++) {
            arr[j] = j * i;
        }
    }
}

void bench_struct(void) {
    struct person {
        int age;
        char name[20];
    } p[10];
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        for (int j = 0; j < 10; j++) {
            p[j].age = j * i;
            strcpy(p[j].name, "John");
        }
    }
}

int main(void) {
    clock_t start, end;
    double elapsed_time;

    printf("Benchmarking...\n");

    start = clock();
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        bench_hello();
    }
    end = clock();
    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Hello, world! benchmark: %f seconds\n", elapsed_time);

    start = clock();
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        bench_strings();
    }
    end = clock();
    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("String benchmark: %f seconds\n", elapsed_time);

    start = clock();
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        bench_array();
    }
    end = clock();
    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Array benchmark: %f seconds\n", elapsed_time);

    start = clock();
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        bench_struct();
    }
    end = clock();
    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Struct benchmark: %f seconds\n", elapsed_time);

    return 0;
}