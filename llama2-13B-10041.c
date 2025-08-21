//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MIN_VALUE -100
#define MAX_VALUE 100

// Statistical Distributions
double uniform_distribution(double min, double max) {
    return min + (double)rand() / RAND_MAX * (max - min);
}

double normal_distribution(double mean, double stddev) {
    return mean + (double)rand() / RAND_MAX * stddev * sqrt(-2 * log(rand()) / (stddev * stddev));
}

double exponential_distribution(double lambda) {
    return -log(rand()) / lambda;
}

// Statistical Functions
double mean(double x[], int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += x[i];
    }
    return sum / n;
}

double variance(double x[], int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += (x[i] - mean(x, n)) * (x[i] - mean(x, n));
    }
    return sum / (n - 1);
}

double standard_deviation(double x[], int n) {
    return sqrt(variance(x, n));
}

// Program
int main() {
    int n = 1000; // sample size
    double x[n]; // sample array
    double mean_x = 0; // sample mean
    double stddev_x = 0; // sample standard deviation

    // Generate a random sample from uniform distribution
    for (int i = 0; i < n; i++) {
        x[i] = uniform_distribution(MIN_VALUE, MAX_VALUE);
        mean_x += x[i];
    }

    // Calculate sample mean and standard deviation
    mean_x /= n;
    stddev_x = standard_deviation(x, n);

    // Generate a random sample from normal distribution
    for (int i = 0; i < n; i++) {
        x[i] = normal_distribution(mean_x, stddev_x);
    }

    // Calculate sample mean and standard deviation
    mean_x = mean(x, n);
    stddev_x = standard_deviation(x, n);

    // Generate a random sample from exponential distribution
    for (int i = 0; i < n; i++) {
        x[i] = exponential_distribution(1);
    }

    // Print the results
    printf("Sample Mean: %f\n", mean_x);
    printf("Sample Standard Deviation: %f\n", stddev_x);
    printf("Sample Variance: %f\n", variance(x, n));
    printf("Sample Exponential Distribution: %f\n", x[0]);

    return 0;
}