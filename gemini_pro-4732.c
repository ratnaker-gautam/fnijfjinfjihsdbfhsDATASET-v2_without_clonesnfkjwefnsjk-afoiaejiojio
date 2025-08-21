//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the data structure for a data point
typedef struct {
    double x;
    double y;
} DataPoint;

// Define the function to calculate the mean of a set of data points
double mean(DataPoint *data, int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += data[i].x;
    }
    return sum / n;
}

// Define the function to calculate the variance of a set of data points
double variance(DataPoint *data, int n) {
    double mean_value = mean(data, n);
    double sum_squared_diff = 0;
    for (int i = 0; i < n; i++) {
        sum_squared_diff += pow((data[i].x - mean_value), 2);
    }
    return sum_squared_diff / n;
}

// Define the function to calculate the covariance of two sets of data points
double covariance(DataPoint *data1, DataPoint *data2, int n) {
    double mean_value_1 = mean(data1, n);
    double mean_value_2 = mean(data2, n);
    double sum_cross_diff = 0;
    for (int i = 0; i < n; i++) {
        sum_cross_diff += (data1[i].x - mean_value_1) * (data2[i].x - mean_value_2);
    }
    return sum_cross_diff / n;
}

// Define the function to calculate the correlation coefficient of two sets of data points
double correlation_coefficient(DataPoint *data1, DataPoint *data2, int n) {
    double cov = covariance(data1, data2, n);
    double var1 = variance(data1, n);
    double var2 = variance(data2, n);
    return cov / (sqrt(var1) * sqrt(var2));
}

// Define the main function
int main() {
    // Create two sets of data points
    DataPoint data1[] = {{1, 2}, {3, 4}, {5, 6}, {7, 8}, {9, 10}};
    DataPoint data2[] = {{2, 4}, {4, 8}, {6, 12}, {8, 16}, {10, 20}};

    // Calculate the mean, variance, covariance, and correlation coefficient of the two sets of data points
    double mean_1 = mean(data1, 5);
    double mean_2 = mean(data2, 5);
    double variance_1 = variance(data1, 5);
    double variance_2 = variance(data2, 5);
    double covariance_1_2 = covariance(data1, data2, 5);
    double correlation_coefficient_1_2 = correlation_coefficient(data1, data2, 5);

    // Print the results
    printf("Mean of data set 1: %.2f\n", mean_1);
    printf("Variance of data set 1: %.2f\n", variance_1);
    printf("Mean of data set 2: %.2f\n", mean_2);
    printf("Variance of data set 2: %.2f\n", variance_2);
    printf("Covariance of data sets 1 and 2: %.2f\n", covariance_1_2);
    printf("Correlation coefficient of data sets 1 and 2: %.2f\n", correlation_coefficient_1_2);

    return 0;
}