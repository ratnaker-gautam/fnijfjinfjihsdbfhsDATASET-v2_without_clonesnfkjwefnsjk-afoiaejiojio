//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the mean of an array
double mean(double* arr, int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

// Function to calculate the variance of an array
double variance(double* arr, int n) {
    double mean_value = mean(arr, n);
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += pow(arr[i] - mean_value, 2);
    }
    return sum / n;
}

// Function to calculate the standard deviation of an array
double standard_deviation(double* arr, int n) {
    return sqrt(variance(arr, n));
}

// Function to calculate the correlation coefficient of two arrays
double correlation_coefficient(double* arr1, double* arr2, int n) {
    double mean1 = mean(arr1, n);
    double mean2 = mean(arr2, n);
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += (arr1[i] - mean1) * (arr2[i] - mean2);
    }
    return sum / (sqrt(variance(arr1, n)) * sqrt(variance(arr2, n)));
}

int main() {
    // Test the functions with some sample data
    double arr1[] = {1, 2, 3, 4, 5};
    double arr2[] = {2, 4, 6, 8, 10};
    int n = 5;

    // Calculate mean, variance, and standard deviation of arr1
    double mean1 = mean(arr1, n);
    double variance1 = variance(arr1, n);
    double std_dev1 = standard_deviation(arr1, n);

    // Calculate mean, variance, and standard deviation of arr2
    double mean2 = mean(arr2, n);
    double variance2 = variance(arr2, n);
    double std_dev2 = standard_deviation(arr2, n);

    // Calculate correlation coefficient between arr1 and arr2
    double corr_coeff = correlation_coefficient(arr1, arr2, n);

    printf("Mean of arr1: %.2f\n", mean1);
    printf("Variance of arr1: %.2f\n", variance1);
    printf("Standard deviation of arr1: %.2f\n", std_dev1);

    printf("Mean of arr2: %.2f\n", mean2);
    printf("Variance of arr2: %.2f\n", variance2);
    printf("Standard deviation of arr2: %.2f\n", std_dev2);

    printf("Correlation coefficient between arr1 and arr2: %.2f\n", corr_coeff);

    return 0;
}