//Falcon-180B DATASET v1.0 Category: Error handling ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
double calculate_mean(double* data, int n);
double calculate_variance(double* data, int n, double mean);
double calculate_standard_deviation(double* data, int n, double mean);

int main() {
    // Initialize variables
    double data[10];
    int n = 10;
    double mean, variance, standard_deviation;
    int i;

    // Generate random data
    srand(time(NULL));
    for (i = 0; i < n; i++) {
        data[i] = rand() % 100;
    }

    // Calculate mean
    mean = calculate_mean(data, n);
    printf("Mean: %.2f\n", mean);

    // Calculate variance
    variance = calculate_variance(data, n, mean);
    printf("Variance: %.2f\n", variance);

    // Calculate standard deviation
    standard_deviation = calculate_standard_deviation(data, n, mean);
    printf("Standard Deviation: %.2f\n", standard_deviation);

    return 0;
}

// Function to calculate mean
double calculate_mean(double* data, int n) {
    double sum = 0;
    int i;

    for (i = 0; i < n; i++) {
        sum += data[i];
    }

    return sum / n;
}

// Function to calculate variance
double calculate_variance(double* data, int n, double mean) {
    double sum = 0;
    int i;

    for (i = 0; i < n; i++) {
        sum += pow(data[i] - mean, 2);
    }

    return sum / n;
}

// Function to calculate standard deviation
double calculate_standard_deviation(double* data, int n, double mean) {
    double variance = calculate_variance(data, n, mean);
    return sqrt(variance);
}