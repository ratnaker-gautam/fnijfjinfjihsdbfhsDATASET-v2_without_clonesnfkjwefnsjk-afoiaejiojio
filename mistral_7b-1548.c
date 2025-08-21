//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100000

double mean(double *arr, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

double variance(double *arr, int n, double mean) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += pow(arr[i] - mean, 2);
    }
    return sum / (n - 1);
}

void generate_random_data(double *arr) {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        arr[i] = (double) rand() / RAND_MAX;
    }
}

int main() {
    double *arr = malloc(N * sizeof(double));
    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    clock_t start, end;
    double mean_val, variance_val;

    start = clock();
    generate_random_data(arr);
    mean_val = mean(arr, N);
    variance_val = variance(arr, N, mean_val);
    end = clock();

    printf("Mean: %.16f\n", mean_val);
    printf("Variance: %.16f\n", variance_val);
    printf("Time taken: %.16f ms\n", (end - start) * 1000.0 / CLOCKS_PER_SEC);

    free(arr);

    return 0;
}