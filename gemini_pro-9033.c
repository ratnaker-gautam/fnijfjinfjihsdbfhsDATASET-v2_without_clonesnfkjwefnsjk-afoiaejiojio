//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of data points
#define NUM_DATA_POINTS 100

// Define the number of features
#define NUM_FEATURES 10

// Define the data type for each data point
typedef struct {
    double features[NUM_FEATURES];
    double label;
} DataPoint;

// Generate random data points
void generate_data(DataPoint* data, int num_data_points) {
    for (int i = 0; i < num_data_points; i++) {
        for (int j = 0; j < NUM_FEATURES; j++) {
            data[i].features[j] = (double) rand() / RAND_MAX;
        }
        data[i].label = (double) rand() / RAND_MAX;
    }
}

// Calculate the mean of a feature
double calculate_mean(double* feature, int num_data_points) {
    double sum = 0.0;
    for (int i = 0; i < num_data_points; i++) {
        sum += feature[i];
    }
    return sum / num_data_points;
}

// Calculate the standard deviation of a feature
double calculate_standard_deviation(double* feature, int num_data_points) {
    double mean = calculate_mean(feature, num_data_points);
    double sum_of_squared_differences = 0.0;
    for (int i = 0; i < num_data_points; i++) {
        sum_of_squared_differences += pow(feature[i] - mean, 2);
    }
    return sqrt(sum_of_squared_differences / num_data_points);
}

// Calculate the covariance between two features
double calculate_covariance(double* feature1, double* feature2, int num_data_points) {
    double mean1 = calculate_mean(feature1, num_data_points);
    double mean2 = calculate_mean(feature2, num_data_points);
    double sum_of_products = 0.0;
    for (int i = 0; i < num_data_points; i++) {
        sum_of_products += (feature1[i] - mean1) * (feature2[i] - mean2);
    }
    return sum_of_products / num_data_points;
}

// Calculate the correlation between two features
double calculate_correlation(double* feature1, double* feature2, int num_data_points) {
    double covariance = calculate_covariance(feature1, feature2, num_data_points);
    double standard_deviation1 = calculate_standard_deviation(feature1, num_data_points);
    double standard_deviation2 = calculate_standard_deviation(feature2, num_data_points);
    return covariance / (standard_deviation1 * standard_deviation2);
}

// Print the summary statistics for the data
void print_summary_statistics(DataPoint* data, int num_data_points) {
    for (int i = 0; i < NUM_FEATURES; i++) {
        printf("Feature %d:\n", i + 1);
        printf("Mean: %.2f\n", calculate_mean(data[i].features, num_data_points));
        printf("Standard deviation: %.2f\n", calculate_standard_deviation(data[i].features, num_data_points));
    }
}

// Print the correlation matrix for the data
void print_correlation_matrix(DataPoint* data, int num_data_points) {
    printf("Correlation matrix:\n");
    for (int i = 0; i < NUM_FEATURES; i++) {
        for (int j = 0; j < NUM_FEATURES; j++) {
            printf("%.2f ", calculate_correlation(data[i].features, data[j].features, num_data_points));
        }
        printf("\n");
    }
}

int main() {
    // Generate the data
    DataPoint data[NUM_DATA_POINTS];
    generate_data(data, NUM_DATA_POINTS);

    // Print the summary statistics
    print_summary_statistics(data, NUM_DATA_POINTS);

    // Print the correlation matrix
    print_correlation_matrix(data, NUM_DATA_POINTS);

    return 0;
}