//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_DATA 1000
#define MAX_FEATURES 5

typedef struct {
    double features[MAX_FEATURES];
    int label;
} DataPoint;

void randomize_data(DataPoint *data, int count) {
    srand(time(0));
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < MAX_FEATURES; j++) {
            data[i].features[j] = (double)(rand() % 100) / 10.0; // Random features in range [0, 10]
        }
        data[i].label = rand() % 2; // Binary labels (0 or 1)
    }
}

double euclidean_distance(DataPoint a, DataPoint b) {
    double sum = 0.0;
    for (int i = 0; i < MAX_FEATURES; i++) {
        sum += pow((a.features[i] - b.features[i]), 2);
    }
    return sqrt(sum);
}

int knn_predict(DataPoint *train_data, int train_count, DataPoint *test_data, int k) {
    double distances[MAX_DATA];
    int labels[MAX_DATA];

    for (int i = 0; i < train_count; i++) {
        distances[i] = euclidean_distance(train_data[i], *test_data);
        labels[i] = train_data[i].label;
    }

    // Simple bubble sort for distances and labels
    for (int i = 0; i < train_count - 1; i++) {
        for (int j = 0; j < train_count - i - 1; j++) {
            if (distances[j] > distances[j + 1]) {
                // Swap distances
                double temp_distance = distances[j];
                distances[j] = distances[j + 1];
                distances[j + 1] = temp_distance;

                // Swap labels
                int temp_label = labels[j];
                labels[j] = labels[j + 1];
                labels[j + 1] = temp_label;
            }
        }
    }

    // Count nearest k labels
    int count[2] = {0, 0};
    for (int i = 0; i < k; i++) {
        count[labels[i]]++;
    }

    return (count[0] > count[1]) ? 0 : 1; // Return the majority label
}

void print_dataset(DataPoint *data, int count) {
    printf("Dataset:\n");
    for (int i = 0; i < count; i++) {
        printf("DataPoint %d: [", i);
        for (int j = 0; j < MAX_FEATURES; j++) {
            printf("%0.2f", data[i].features[j]);
            if (j < MAX_FEATURES - 1) {
                printf(", ");
            }
        }
        printf("] => Label: %d\n", data[i].label);
    }
}

int main() {
    DataPoint train_data[MAX_DATA];
    int train_count = 100;
    DataPoint test_data;

    randomize_data(train_data, train_count);
    test_data.features[0] = 7.5; // Point to classify
    test_data.features[1] = 3.5;
    test_data.features[2] = 2.0;
    test_data.features[3] = 5.0;
    test_data.features[4] = 1.0;

    print_dataset(train_data, train_count);

    int k = 5; // Choosing k
    int predicted_label = knn_predict(train_data, train_count, &test_data, k);
    
    printf("Predicted label for test data point: %d\n", predicted_label);
    return 0;
}