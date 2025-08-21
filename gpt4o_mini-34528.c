//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DATA_POINTS 100
#define MAX_FEATURES 10
#define THRESHOLD 0.5

typedef struct {
    double features[MAX_FEATURES];
    int label;
} DataPoint;

DataPoint dataset[MAX_DATA_POINTS];
int total_data_points = 0;

// Function to calculate Euclidean distance between two points
double euclidean_distance(double *point1, double *point2, int features) {
    double sum = 0.0;
    for (int i = 0; i < features; i++) {
        sum += pow(point1[i] - point2[i], 2);
    }
    return sqrt(sum);
}

// Function to generate synthetic data for testing
void generate_data() {
    for (int i = 0; i < MAX_DATA_POINTS; i++) {
        dataset[i].label = i % 2; // Alternating labels 0 and 1
        for (int j = 0; j < MAX_FEATURES; j++) {
            dataset[i].features[j] = (double)(rand() % 100) / 100.0; // Random values between 0 and 1
        }
    }
    total_data_points = MAX_DATA_POINTS;
}

// Function to classify a new data point using K-NN
int classify(DataPoint new_point, int k) {
    double distances[MAX_DATA_POINTS];
    int labels[MAX_DATA_POINTS];

    // Calculate distances
    for (int i = 0; i < total_data_points; i++) {
        distances[i] = euclidean_distance(new_point.features, dataset[i].features, MAX_FEATURES);
        labels[i] = dataset[i].label;
    }

    // Sort distances and keep track of labels
    for (int i = 0; i < total_data_points - 1; i++) {
        for (int j = 0; j < total_data_points - i - 1; j++) {
            if (distances[j] > distances[j + 1]) {
                double temp_dist = distances[j];
                distances[j] = distances[j + 1];
                distances[j + 1] = temp_dist;

                int temp_label = labels[j];
                labels[j] = labels[j + 1];
                labels[j + 1] = temp_label;
            }
        }
    }

    // Count the labels of the k nearest neighbors
    int count[2] = {0, 0};
    for (int i = 0; i < k; i++) {
        count[labels[i]]++;
    }

    // Return the majority label
    return (count[0] > count[1]) ? 0 : 1;
}

// Main execution function
int main() {
    srand(time(NULL));
    
    // Step 1: Generate synthetic data
    generate_data();
    
    // Step 2: Create new data points to classify
    DataPoint new_point;
    for (int j = 0; j < MAX_FEATURES; j++) {
        new_point.features[j] = (double)(rand() % 100) / 100.0; // New random point
    }

    // Step 3: Classify the new point
    int k = 3; // Number of neighbors
    int result = classify(new_point, k);
    
    // Step 4: Output the result
    printf("Classified label for the new data point: %d\n", result);
    
    return 0;
}