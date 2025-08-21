//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DATA 1000
#define MAX_FEATURES 100

// Data structure to store the data
struct data {
    double features[MAX_FEATURES];
    double label;
};

// Function to read the data from a file
int read_data(struct data *data, int *num_data, int *num_features, char *filename) {
    FILE *fp;
    int i, j;

    // Open the file
    fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    // Read the number of data points and features
    fscanf(fp, "%d %d", num_data, num_features);

    // Read the data
    for (i = 0; i < *num_data; i++) {
        for (j = 0; j < *num_features; j++) {
            fscanf(fp, "%lf", &data[i].features[j]);
        }
        fscanf(fp, "%lf", &data[i].label);
    }

    // Close the file
    fclose(fp);

    return 0;
}

// Function to print the data
void print_data(struct data *data, int num_data, int num_features) {
    int i, j;

    for (i = 0; i < num_data; i++) {
        for (j = 0; j < num_features; j++) {
            printf("%lf ", data[i].features[j]);
        }
        printf("%lf\n", data[i].label);
    }
}

// Function to calculate the mean of a feature
double mean(struct data *data, int num_data, int feature_index) {
    double sum = 0.0;
    int i;

    for (i = 0; i < num_data; i++) {
        sum += data[i].features[feature_index];
    }

    return sum / num_data;
}

// Function to calculate the standard deviation of a feature
double standard_deviation(struct data *data, int num_data, int feature_index) {
    double mean_value = mean(data, num_data, feature_index);
    double sum = 0.0;
    int i;

    for (i = 0; i < num_data; i++) {
        sum += pow(data[i].features[feature_index] - mean_value, 2);
    }

    return sqrt(sum / num_data);
}

// Function to calculate the covariance between two features
double covariance(struct data *data, int num_data, int feature_index1, int feature_index2) {
    double mean_value1 = mean(data, num_data, feature_index1);
    double mean_value2 = mean(data, num_data, feature_index2);
    double sum = 0.0;
    int i;

    for (i = 0; i < num_data; i++) {
        sum += (data[i].features[feature_index1] - mean_value1) * (data[i].features[feature_index2] - mean_value2);
    }

    return sum / num_data;
}

// Function to calculate the correlation coefficient between two features
double correlation_coefficient(struct data *data, int num_data, int feature_index1, int feature_index2) {
    double covariance_value = covariance(data, num_data, feature_index1, feature_index2);
    double standard_deviation1 = standard_deviation(data, num_data, feature_index1);
    double standard_deviation2 = standard_deviation(data, num_data, feature_index2);

    return covariance_value / (standard_deviation1 * standard_deviation2);
}

// Main function
int main() {
    // Declare the data structure
    struct data data[MAX_DATA];

    // Read the data from the file
    int num_data, num_features;
    char filename[] = "data.txt";
    if (read_data(data, &num_data, &num_features, filename) != 0) {
        return -1;
    }

    // Print the data
    printf("Data:\n");
    print_data(data, num_data, num_features);

    // Calculate the mean of each feature
    printf("\nMean of each feature:\n");
    for (int i = 0; i < num_features; i++) {
        printf("Feature %d: %lf\n", i, mean(data, num_data, i));
    }

    // Calculate the standard deviation of each feature
    printf("\nStandard deviation of each feature:\n");
    for (int i = 0; i < num_features; i++) {
        printf("Feature %d: %lf\n", i, standard_deviation(data, num_data, i));
    }

    // Calculate the covariance between each pair of features
    printf("\nCovariance between each pair of features:\n");
    for (int i = 0; i < num_features; i++) {
        for (int j = 0; j < num_features; j++) {
            printf("Covariance between feature %d and feature %d: %lf\n", i, j, covariance(data, num_data, i, j));
        }
    }

    // Calculate the correlation coefficient between each pair of features
    printf("\nCorrelation coefficient between each pair of features:\n");
    for (int i = 0; i < num_features; i++) {
        for (int j = 0; j < num_features; j++) {
            printf("Correlation coefficient between feature %d and feature %d: %lf\n", i, j, correlation_coefficient(data, num_data, i, j));
        }
    }

    return 0;
}