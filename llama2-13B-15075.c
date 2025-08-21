//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 100000
#define M 1000

int main() {
    int i, j, k;
    double sum = 0;
    double avg = 0;
    double max_sum = 0;
    double min_sum = 100000;
    struct timeval start, end;

    // Initialize arrays
    double arr[N];
    for (i = 0; i < N; i++) {
        arr[i] = (double)i / N;
    }

    // Set random numbers
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            arr[j] = (double)(i * j) / (N * M);
        }
    }

    // Warm up
    for (i = 0; i < 10; i++) {
        for (j = 0; j < N; j++) {
            sum += arr[j];
        }
        avg = sum / N;
        sum = 0;
    }

    // Measure execution time
    gettimeofday(&start, NULL);
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            sum += arr[j];
        }
        avg = sum / N;
        sum = 0;
    }
    gettimeofday(&end, NULL);

    // Calculate execution time
    double elapsed = (end.tv_sec - start.tv_sec) * 1000000 + (end.tv_usec - start.tv_usec);
    double speed = M * N * 1000000 / elapsed;

    // Print results
    printf("Benchmarking results:\n");
    printf("Average time per iteration: %f microseconds\n", elapsed);
    printf("Maximum sum: %f\n", max_sum);
    printf("Minimum sum: %f\n", min_sum);
    printf("Average: %f\n", avg);
    printf("Speed: %f million operations per second\n", speed);

    return 0;
}