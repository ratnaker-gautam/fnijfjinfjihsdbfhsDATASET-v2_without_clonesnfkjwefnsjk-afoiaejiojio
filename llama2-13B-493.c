//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BENCHMARK_ITERATIONS 10000
#define BENCHMARK_SIZE 1024

void benchmark_safe_string_copy(char *dest, const char *src, size_t size) {
    for (size_t i = 0; i < size; i++) {
        dest[i] = src[i];
    }
}

void benchmark_safe_string_concat(char *dest, const char *src1, const char *src2) {
    strcat(dest, src1);
    strcat(dest, src2);
}

void benchmark_safe_string_insert(char *dest, const char *src, size_t pos) {
    for (size_t i = 0; i < pos; i++) {
        dest[i] = dest[i];
    }
    for (size_t i = pos; i < BENCHMARK_SIZE; i++) {
        dest[i] = src[i - pos];
    }
}

void benchmark_safe_string_remove(char *dest, const char *src, size_t pos) {
    for (size_t i = 0; i < pos; i++) {
        dest[i] = dest[i];
    }
    for (size_t i = pos; i < BENCHMARK_SIZE; i++) {
        dest[i] = '\0';
    }
}

int main() {
    char dest[BENCHMARK_SIZE];
    char src1[BENCHMARK_SIZE];
    char src2[BENCHMARK_SIZE];
    char *ptr;

    // Initialize the source strings
    for (size_t i = 0; i < BENCHMARK_SIZE; i++) {
        src1[i] = 'A' + i % 26;
        src2[i] = 'a' + i % 26;
    }

    // Warm up the cache
    for (size_t i = 0; i < BENCHMARK_ITERATIONS; i++) {
        benchmark_safe_string_copy(dest, src1, BENCHMARK_SIZE);
        benchmark_safe_string_concat(dest, src2, BENCHMARK_SIZE);
        benchmark_safe_string_insert(dest, src1, 5);
        benchmark_safe_string_remove(dest, src2, 5);
    }

    // Measure the benchmarks
    for (size_t i = 0; i < BENCHMARK_ITERATIONS; i++) {
        benchmark_safe_string_copy(dest, src1, BENCHMARK_SIZE);
        benchmark_safe_string_concat(dest, src2, BENCHMARK_SIZE);
        benchmark_safe_string_insert(dest, src1, 5);
        benchmark_safe_string_remove(dest, src2, 5);

        // Print the results
        for (size_t j = 0; j < BENCHMARK_SIZE; j++) {
            printf("%c", dest[j]);
        }
        printf("\n");
    }

    return 0;
}