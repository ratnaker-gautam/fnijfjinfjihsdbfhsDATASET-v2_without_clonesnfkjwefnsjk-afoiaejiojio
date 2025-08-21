//MISTRAL-7B DATASET v1.0 Category: Data mining ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define N_SAMPLES 100
#define N_FEATURES 3
#define K 5

typedef struct {
    double features[N_FEATURES];
    int label;
} DataPoint;

double euclidean_distance(double *features1, double *features2, int n_features) {
    double sum_of_squared_differences = 0;
    for (int i = 0; i < n_features; i++) {
        double difference = features1[i] - features2[i];
        sum_of_squared_differences += difference * difference;
    }
    return sqrt(sum_of_squared_differences);
}

int predict_label(DataPoint query, DataPoint *training_data, int n_training_data) {
    int *votes = calloc(K, sizeof(int));
    int label_with_max_votes = 0;
    double smallest_distance = INFINITY;

    for (int i = 0; i < n_training_data; i++) {
        double distance = euclidean_distance(query.features, training_data[i].features, N_FEATURES);
        if (distance < smallest_distance) {
            smallest_distance = distance;
            label_with_max_votes = training_data[i].label;
            for (int j = 0; j < K; j++) {
                votes[j] = training_data[i].label;
            }
        }
    }

    for (int i = 0; i < K; i++) {
        if (votes[i] != label_with_max_votes) {
            label_with_max_votes = (label_with_max_votes + votes[i]) / 2;
        }
    }

    free(votes);
    return label_with_max_votes;
}

int main() {
    DataPoint training_data[N_SAMPLES];
    int labels[N_SAMPLES];

    for (int i = 0; i < N_SAMPLES; i++) {
        training_data[i].label = (i % 2 == 0) ? 0 : 1;
        for (int j = 0; j < N_FEATURES; j++) {
            training_data[i].features[j] = (double) rand() / RAND_MAX;
        }
        labels[i] = training_data[i].label;
    }

    DataPoint query;
    for (int i = 0; i < N_FEATURES; i++) {
        scanf("%lf", &query.features[i]);
    }

    int predicted_label = predict_label(query, training_data, N_SAMPLES);
    printf("Predicted label: %d\n", predicted_label);

    return 0;
}