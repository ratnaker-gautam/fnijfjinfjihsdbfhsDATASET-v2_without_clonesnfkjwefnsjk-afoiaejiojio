//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define N 10000
#define M 1000

int main() {
    int i, j, k;
    double mean, var, stddev, avg_time;
    struct timeval start, end;
    struct timespec start_ts, end_ts;

    srand(time(NULL));

    // Initialize arrays
    double *arr1 = malloc(N * sizeof(double));
    double *arr2 = malloc(N * sizeof(double));
    double *arr3 = malloc(N * sizeof(double));
    double *arr4 = malloc(N * sizeof(double));

    for (i = 0; i < N; i++) {
        arr1[i] = drand48() * 100 - 50;
        arr2[i] = drand48() * 100 - 50;
        arr3[i] = drand48() * 100 - 50;
        arr4[i] = drand48() * 100 - 50;
    }

    // Function 1: Randomized selection
    clock_gettime(CLOCK_MONOTONIC, &start_ts);
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            int index = (int)(drand48() * N);
            arr2[index] = arr1[j];
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &end_ts);
    avg_time = (end_ts.tv_sec - start_ts.tv_sec) +
                    (end_ts.tv_nsec - start_ts.tv_nsec) * 1.0e-6;
    printf("Function 1: Randomized selection time = %lf s\n", avg_time);

    // Function 2: Quickselect
    clock_gettime(CLOCK_MONOTONIC, &start_ts);
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            int index = quickselect(arr1, 0, N - 1, arr2[j]);
            arr3[index] = arr1[j];
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &end_ts);
    avg_time = (end_ts.tv_sec - start_ts.tv_sec) +
                    (end_ts.tv_nsec - start_ts.tv_nsec) * 1.0e-6;
    printf("Function 2: Quickselect time = %lf s\n", avg_time);

    // Function 3: Median of 3
    clock_gettime(CLOCK_MONOTONIC, &start_ts);
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            int index1 = (int)(drand48() * N);
            int index2 = (int)(drand48() * N);
            int index3 = (int)(drand48() * N);
            arr4[index1] = arr1[j];
            arr4[index2] = arr2[j];
            arr4[index3] = arr3[j];
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &end_ts);
    avg_time = (end_ts.tv_sec - start_ts.tv_sec) +
                    (end_ts.tv_nsec - start_ts.tv_nsec) * 1.0e-6;
    printf("Function 3: Median of 3 time = %lf s\n", avg_time);

    free(arr1);
    free(arr2);
    free(arr3);
    free(arr4);

    return 0;
}

int quickselect(double *arr, int low, int high, double target) {
    int i, j, pivot;
    double pivot_val;

    if (low == high) {
        return low;
    }

    pivot = (low + high) / 2;
    pivot_val = arr[pivot];

    if (pivot_val < target) {
        low = pivot + 1;
    } else {
        high = pivot - 1;
    }

    return quickselect(arr, low, high, target);
}