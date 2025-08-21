//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the mean of an array of numbers
double mean(double *data, int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += data[i];
    }
    return sum / n;
}

// Function to calculate the standard deviation of an array of numbers
double stddev(double *data, int n) {
    double mu = mean(data, n);
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += pow(data[i] - mu, 2);
    }
    return sqrt(sum / (n - 1));
}

// Function to calculate the variance of an array of numbers
double variance(double *data, int n) {
    return pow(stddev(data, n), 2);
}

// Function to calculate the covariance of two arrays of numbers
double covariance(double *data1, double *data2, int n) {
    double mu1 = mean(data1, n);
    double mu2 = mean(data2, n);
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += (data1[i] - mu1) * (data2[i] - mu2);
    }
    return sum / (n - 1);
}

// Function to calculate the correlation coefficient of two arrays of numbers
double correlation(double *data1, double *data2, int n) {
    return covariance(data1, data2, n) / (stddev(data1, n) * stddev(data2, n));
}

int main() {
    // Define an array of numbers
    double data[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int n = sizeof(data) / sizeof(data[0]);

    // Calculate the mean, standard deviation, variance, covariance, and correlation coefficient of the array
    double mu = mean(data, n);
    double sigma = stddev(data, n);
    double var = variance(data, n);
    double cov = covariance(data, data, n);
    double corr = correlation(data, data, n);

    // Print the results
    printf("Mean: %f\n", mu);
    printf("Standard deviation: %f\n", sigma);
    printf("Variance: %f\n", var);
    printf("Covariance: %f\n", cov);
    printf("Correlation coefficient: %f\n", corr);

    return 0;
}