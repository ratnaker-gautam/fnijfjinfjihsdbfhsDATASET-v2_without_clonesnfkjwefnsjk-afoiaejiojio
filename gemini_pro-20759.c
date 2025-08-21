//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Function to calculate the binomial coefficient
int binomial_coefficient(int n, int k) {
    return factorial(n) / (factorial(k) * factorial(n - k));
}

// Function to calculate the binomial distribution
double binomial_distribution(int n, int k, double p) {
    return binomial_coefficient(n, k) * pow(p, k) * pow(1 - p, n - k);
}

// Function to calculate the mean of a binomial distribution
double mean_binomial_distribution(int n, double p) {
    return n * p;
}

// Function to calculate the variance of a binomial distribution
double variance_binomial_distribution(int n, double p) {
    return n * p * (1 - p);
}

// Function to calculate the standard deviation of a binomial distribution
double standard_deviation_binomial_distribution(int n, double p) {
    return sqrt(variance_binomial_distribution(n, p));
}

int main() {
    // Calculate the binomial distribution for n = 10, k = 5, and p = 0.5
    double distribution = binomial_distribution(10, 5, 0.5);

    // Calculate the mean of the binomial distribution
    double mean = mean_binomial_distribution(10, 0.5);

    // Calculate the variance of the binomial distribution
    double variance = variance_binomial_distribution(10, 0.5);

    // Calculate the standard deviation of the binomial distribution
    double standard_deviation = standard_deviation_binomial_distribution(10, 0.5);

    // Print the results
    printf("Binomial distribution: %f\n", distribution);
    printf("Mean: %f\n", mean);
    printf("Variance: %f\n", variance);
    printf("Standard deviation: %f\n", standard_deviation);

    return 0;
}