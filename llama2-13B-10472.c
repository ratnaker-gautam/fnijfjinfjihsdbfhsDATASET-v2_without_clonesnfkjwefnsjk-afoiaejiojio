//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#define BENCHMARK_ITERATIONS 100000
#define BENCHMARK_ARRAY_SIZE 1024
#define BENCHMARK_STRLEN 256

static void bench_array_ops(void) {
    int arr[BENCHMARK_ARRAY_SIZE];
    for (int i = 0; i < BENCHMARK_ARRAY_SIZE; i++) {
        arr[i] = i * 2;
    }

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        for (int j = 0; j < BENCHMARK_ARRAY_SIZE; j++) {
            arr[j] = arr[j] + 1;
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1000000000;
    printf("Array ops took %lf seconds\n", elapsed);
}

static void bench_string_ops(void) {
    char str[BENCHMARK_STRLEN];
    for (int i = 0; i < BENCHMARK_STRLEN; i++) {
        str[i] = 'a' + i % 26;
    }

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        for (int j = 0; j < BENCHMARK_STRLEN; j++) {
            str[j] = str[j] + 1;
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1000000000;
    printf("String ops took %lf seconds\n", elapsed);
}

int main(void) {
    bench_array_ops();
    bench_string_ops();
    return 0;
}