//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of data points and features
#define MAX_DATA_POINTS 1000
#define MAX_FEATURES 100

// Define the data structure for a data point
typedef struct {
    double features[MAX_FEATURES];
    int label;
} DataPoint;

// Define the data structure for a dataset
typedef struct {
    DataPoint data_points[MAX_DATA_POINTS];
    int num_data_points;
    int num_features;
} Dataset;

// Load a dataset from a file
Dataset load_dataset(char *filename) {
    Dataset dataset;
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    // Read the number of data points and features
    fscanf(fp, "%d %d", &dataset.num_data_points, &dataset.num_features);

    // Read the data points
    for (int i = 0; i < dataset.num_data_points; i++) {
        for (int j = 0; j < dataset.num_features; j++) {
            fscanf(fp, "%lf", &dataset.data_points[i].features[j]);
        }
        fscanf(fp, "%d", &dataset.data_points[i].label);
    }

    fclose(fp);

    return dataset;
}

// Print a dataset
void print_dataset(Dataset dataset) {
    for (int i = 0; i < dataset.num_data_points; i++) {
        for (int j = 0; j < dataset.num_features; j++) {
            printf("%lf ", dataset.data_points[i].features[j]);
        }
        printf("%d\n", dataset.data_points[i].label);
    }
}

// Calculate the mean of a feature
double mean(Dataset dataset, int feature_index) {
    double sum = 0.0;
    for (int i = 0; i < dataset.num_data_points; i++) {
        sum += dataset.data_points[i].features[feature_index];
    }
    return sum / dataset.num_data_points;
}

// Calculate the variance of a feature
double variance(Dataset dataset, int feature_index) {
    double mean_value = mean(dataset, feature_index);
    double sum_of_squared_differences = 0.0;
    for (int i = 0; i < dataset.num_data_points; i++) {
        sum_of_squared_differences += pow(dataset.data_points[i].features[feature_index] - mean_value, 2);
    }
    return sum_of_squared_differences / (dataset.num_data_points - 1);
}

// Calculate the covariance between two features
double covariance(Dataset dataset, int feature_index1, int feature_index2) {
    double mean_value1 = mean(dataset, feature_index1);
    double mean_value2 = mean(dataset, feature_index2);
    double sum_of_products = 0.0;
    for (int i = 0; i < dataset.num_data_points; i++) {
        sum_of_products += (dataset.data_points[i].features[feature_index1] - mean_value1) * (dataset.data_points[i].features[feature_index2] - mean_value2);
    }
    return sum_of_products / (dataset.num_data_points - 1);
}

// Calculate the correlation between two features
double correlation(Dataset dataset, int feature_index1, int feature_index2) {
    double covariance_value = covariance(dataset, feature_index1, feature_index2);
    double variance_value1 = variance(dataset, feature_index1);
    double variance_value2 = variance(dataset, feature_index2);
    return covariance_value / (sqrt(variance_value1) * sqrt(variance_value2));
}

// Main function
int main() {
    // Load the dataset
    Dataset dataset = load_dataset("data.txt");

    // Print the dataset
    print_dataset(dataset);

    // Calculate the mean of each feature
    for (int i = 0; i < dataset.num_features; i++) {
        double mean_value = mean(dataset, i);
        printf("Mean of feature %d: %lf\n", i, mean_value);
    }

    // Calculate the variance of each feature
    for (int i = 0; i < dataset.num_features; i++) {
        double variance_value = variance(dataset, i);
        printf("Variance of feature %d: %lf\n", i, variance_value);
    }

    // Calculate the covariance between each pair of features
    for (int i = 0; i < dataset.num_features; i++) {
        for (int j = 0; j < dataset.num_features; j++) {
            double covariance_value = covariance(dataset, i, j);
            printf("Covariance between feature %d and feature %d: %lf\n", i, j, covariance_value);
        }
    }

    // Calculate the correlation between each pair of features
    for (int i = 0; i < dataset.num_features; i++) {
        for (int j = 0; j < dataset.num_features; j++) {
            double correlation_value = correlation(dataset, i, j);
            printf("Correlation between feature %d and feature %d: %lf\n", i, j, correlation_value);
        }
    }

    return 0;
}