//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 100

int main() {
    // Generate a random signal
    double x[N];
    for (int i = 0; i < N; i++) {
        x[i] = rand() / (double)RAND_MAX;
    }

    // Calculate the mean of the signal
    double mean = 0;
    for (int i = 0; i < N; i++) {
        mean += x[i];
    }
    mean /= N;

    // Calculate the standard deviation of the signal
    double stddev = 0;
    for (int i = 0; i < N; i++) {
        stddev += pow(x[i] - mean, 2);
    }
    stddev /= N;
    stddev = sqrt(stddev);

    // Calculate the median of the signal
    double median;
    if (N % 2 == 0) {
        median = (x[N / 2 - 1] + x[N / 2]) / 2;
    } else {
        median = x[N / 2];
    }

    // Calculate the interquartile range of the signal
    double q1, q3;
    if (N % 4 == 0) {
        q1 = (x[N / 4 - 1] + x[N / 4]) / 2;
        q3 = (x[3 * N / 4 - 1] + x[3 * N / 4]) / 2;
    } else {
        q1 = x[N / 4];
        q3 = x[3 * N / 4];
    }
    double iqr = q3 - q1;

    // Print the results
    printf("Mean: %.3f\n", mean);
    printf("Standard deviation: %.3f\n", stddev);
    printf("Median: %.3f\n", median);
    printf("Interquartile range: %.3f\n", iqr);

    return 0;
}