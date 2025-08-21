//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: optimized
#include <stdio.h>
#include <time.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define N 1000000
#define M 1000

struct timeval start, end;

void init_timing() {
    gettimeofday(&start, NULL);
}

void stop_timing() {
    gettimeofday(&end, NULL);
}

int main() {
    int i, j, k;
    double t1, t2, t3;
    long long sum = 0;

    // Initialize arrays
    int arr1[N] = {0};
    int arr2[N] = {0};
    int arr3[N] = {0};

    // Fill arrays with random numbers
    for (i = 0; i < N; i++) {
        arr1[i] = rand() % M;
        arr2[i] = rand() % M;
        arr3[i] = arr1[i] + arr2[i];
    }

    // Benchmarking loop
    for (k = 0; k < 1000; k++) {
        // Loop 1: Addition
        for (j = 0; j < N; j++) {
            sum += arr1[j] + arr2[j];
        }
        t1 = gettimeofday(&start, NULL);
        for (j = 0; j < N; j++) {
            sum += arr1[j] + arr2[j];
        }
        t2 = gettimeofday(&end, NULL);
        t3 = (double)(t2 - t1) / CLOCKS_PER_SEC;
        printf("Loop 1: %lf seconds\n", t3);

        // Loop 2: Multiplication
        for (j = 0; j < N; j++) {
            sum += arr1[j] * arr2[j];
        }
        t1 = gettimeofday(&start, NULL);
        for (j = 0; j < N; j++) {
            sum += arr1[j] * arr2[j];
        }
        t2 = gettimeofday(&end, NULL);
        t3 = (double)(t2 - t1) / CLOCKS_PER_SEC;
        printf("Loop 2: %lf seconds\n", t3);

        // Loop 3: Addition with accumulation
        for (j = 0; j < N; j++) {
            sum += arr1[j] + arr2[j] + arr3[j];
        }
        t1 = gettimeofday(&start, NULL);
        for (j = 0; j < N; j++) {
            sum += arr1[j] + arr2[j] + arr3[j];
        }
        t2 = gettimeofday(&end, NULL);
        t3 = (double)(t2 - t1) / CLOCKS_PER_SEC;
        printf("Loop 3: %lf seconds\n", t3);
    }

    // Print final sum
    printf("Final sum: %lld\n", sum);

    return 0;
}