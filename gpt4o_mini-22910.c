//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DATA_POINTS 1000
#define MAX_FEATURES 10
#define MAX_LABEL_LENGTH 20

typedef struct {
    double features[MAX_FEATURES];
    char label[MAX_LABEL_LENGTH];
} DataPoint;

typedef struct {
    DataPoint data[MAX_DATA_POINTS];
    int size;
} Dataset;

// Function prototypes
void generate_random_data(Dataset *dataset, int num_points);
void print_dataset(const Dataset *dataset);
void k_means_clustering(Dataset *dataset, int k);
void initialize_centroids(DataPoint centroids[], Dataset *dataset, int k);
void assign_clusters(Dataset *dataset, DataPoint centroids[], int clusters[], int k);
void update_centroids(DataPoint centroids[], Dataset *dataset, int clusters[], int k);
double euclidean_distance(const DataPoint *a, const DataPoint *b);

int main() {
    Dataset dataset = {.size = 0};
    int num_points = 100;
    int k = 3;

    srand(time(0));
    generate_random_data(&dataset, num_points);
    print_dataset(&dataset);
    
    printf("\nStarting K-Means Clustering with k=%d...\n", k);
    k_means_clustering(&dataset, k);
    
    return 0;
}

void generate_random_data(Dataset *dataset, int num_points) {
    for (int i = 0; i < num_points; i++) {
        for (int j = 0; j < MAX_FEATURES; j++) {
            dataset->data[i].features[j] = (double)(rand() % 100) + (rand() % 100) / 100.0;
        }

        snprintf(dataset->data[i].label, MAX_LABEL_LENGTH, "Point_%d", i);
    }
    dataset->size = num_points;
}

void print_dataset(const Dataset *dataset) {
    printf("Dataset (%d Points):\n", dataset->size);
    for (int i = 0; i < dataset->size; i++) {
        printf("Label: %s | Features: ", dataset->data[i].label);
        for (int j = 0; j < MAX_FEATURES; j++) {
            printf("%.2f ", dataset->data[i].features[j]);
        }
        printf("\n");
    }
}

void k_means_clustering(Dataset *dataset, int k) {
    DataPoint centroids[k];
    int clusters[MAX_DATA_POINTS];

    initialize_centroids(centroids, dataset, k);
    
    int iterations = 0;
    int has_changed = 1;

    while (has_changed) {
        has_changed = 0;

        assign_clusters(dataset, centroids, clusters, k);
        update_centroids(centroids, dataset, clusters, k);
        iterations++;

        printf("Iteration %d: Cluster Assignments: ", iterations);
        for (int i = 0; i < dataset->size; i++) {
            printf("%d ", clusters[i]);
        }
        printf("\n");
    }
}

void initialize_centroids(DataPoint centroids[], Dataset *dataset, int k) {
    for (int i = 0; i < k; i++) {
        centroids[i] = dataset->data[rand() % dataset->size];
    }
}

void assign_clusters(Dataset *dataset, DataPoint centroids[], int clusters[], int k) {
    for (int i = 0; i < dataset->size; i++) {
        double min_distance = __DBL_MAX__;
        int assigned_cluster = -1;

        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(&dataset->data[i], &centroids[j]);
            if (distance < min_distance) {
                min_distance = distance;
                assigned_cluster = j;
            }
        }

        clusters[i] = assigned_cluster;
    }
}

void update_centroids(DataPoint centroids[], Dataset *dataset, int clusters[], int k) {
    int count[k];
    memset(count, 0, sizeof(count));
    
    for (int j = 0; j < k; j++) {
        memset(&centroids[j], 0, sizeof(DataPoint));
    }

    for (int i = 0; i < dataset->size; i++) {
        int cluster = clusters[i];
        count[cluster]++;
        for (int f = 0; f < MAX_FEATURES; f++) {
            centroids[cluster].features[f] += dataset->data[i].features[f];
        }
    }

    for (int j = 0; j < k; j++) {
        if (count[j] > 0) {
            for (int f = 0; f < MAX_FEATURES; f++) {
                centroids[j].features[f] /= count[j];
            }
        }
    }
}

double euclidean_distance(const DataPoint *a, const DataPoint *b) {
    double distance = 0.0;
    for (int i = 0; i < MAX_FEATURES; i++) {
        distance += (a->features[i] - b->features[i]) * (a->features[i] - b->features[i]);
    }
    return sqrt(distance);
}