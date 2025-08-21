//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000000 // Number of elements
#define TRIALS 10 // Number of trials for averaging

// Function to generate random numbers
void generate_random_numbers(double *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = (double)rand() / RAND_MAX * 100.0; // Random numbers between 0 and 100
    }
}

// Function to compute the mean of the array
double compute_mean(const double *arr, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

// Function to compute the standard deviation of the array
double compute_stddev(const double *arr, int n, double mean) {
    double sum_sq_diff = 0.0;
    for (int i = 0; i < n; i++) {
        sum_sq_diff += (arr[i] - mean) * (arr[i] - mean);
    }
    return sqrt(sum_sq_diff / n);
}

// Function to benchmark the mean and standard deviation computation
void benchmark() {
    double *data = malloc(N * sizeof(double));
    if (data == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    clock_t start, end;
    double duration_mean[TRIALS], duration_stddev[TRIALS];

    for (int trial = 0; trial < TRIALS; trial++) {
        generate_random_numbers(data, N);

        // Benchmark mean computation
        start = clock();
        double mean = compute_mean(data, N);
        end = clock();
        duration_mean[trial] = (double)(end - start) / CLOCKS_PER_SEC;

        // Benchmark standard deviation computation
        start = clock();
        double stddev = compute_stddev(data, N, mean);
        end = clock();
        duration_stddev[trial] = (double)(end - start) / CLOCKS_PER_SEC;

        // Display results for the trial
        printf("Trial %d: Mean = %f, StdDev = %f\n", trial + 1, mean, stddev);
    }

    // Compute average durations
    double avg_duration_mean = 0.0, avg_duration_stddev = 0.0;
    for (int i = 0; i < TRIALS; i++) {
        avg_duration_mean += duration_mean[i];
        avg_duration_stddev += duration_stddev[i];
    }
    avg_duration_mean /= TRIALS;
    avg_duration_stddev /= TRIALS;

    printf("\nAverage duration for mean computation: %f seconds\n", avg_duration_mean);
    printf("Average duration for stddev computation: %f seconds\n", avg_duration_stddev);

    free(data);
}

int main() {
    // Seed random number generator for variability
    srand(time(NULL));

    printf("=== Benchmarking Mean and Standard Deviation Computation ===\n");
    benchmark();

    return 0;
}