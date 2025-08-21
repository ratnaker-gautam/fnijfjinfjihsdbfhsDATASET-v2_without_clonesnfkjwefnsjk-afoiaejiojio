//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_DATA_POINTS 100
#define MAX_FEATURES 10

typedef struct {
    double features[MAX_FEATURES];
    double label;
} DataPoint;

typedef struct {
    DataPoint data[MAX_DATA_POINTS];
    int count;
} Dataset;

// Function prototypes
void loadData(const char *filename, Dataset *dataset);
void calculateStatistics(Dataset *dataset, double *mean, double *stdDev);
void normalizeData(Dataset *dataset);
void printStatistics(double *mean, double *stdDev);

int main() {
    Dataset dataset;
    dataset.count = 0;
    double mean[MAX_FEATURES] = {0};
    double stdDev[MAX_FEATURES] = {0};

    // Load data from a CSV file
    loadData("data.csv", &dataset);

    // Calculate mean and standard deviation for each feature
    calculateStatistics(&dataset, mean, stdDev);

    // Normalize data
    normalizeData(&dataset);

    // Print statistics
    printStatistics(mean, stdDev);

    return 0;
}

void loadData(const char *filename, Dataset *dataset) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[256];
    while (fgets(line, sizeof(line), file) && dataset->count < MAX_DATA_POINTS) {
        char *token = strtok(line, ",");
        int featureIndex = 0;

        while (token != NULL && featureIndex < MAX_FEATURES) {
            if (featureIndex < MAX_FEATURES - 1) {
                dataset->data[dataset->count].features[featureIndex] = atof(token);
            } else {
                dataset->data[dataset->count].label = atof(token);
            }
            token = strtok(NULL, ",");
            featureIndex++;
        }
        dataset->count++;
    }

    fclose(file);
}

void calculateStatistics(Dataset *dataset, double *mean, double *stdDev) {
    for (int i = 0; i < dataset->count; i++) {
        for (int j = 0; j < MAX_FEATURES - 1; j++) {
            mean[j] += dataset->data[i].features[j];
        }
    }

    for (int j = 0; j < MAX_FEATURES - 1; j++) {
        mean[j] /= dataset->count;
    }

    for (int i = 0; i < dataset->count; i++) {
        for (int j = 0; j < MAX_FEATURES - 1; j++) {
            stdDev[j] += pow(dataset->data[i].features[j] - mean[j], 2);
        }
    }

    for (int j = 0; j < MAX_FEATURES - 1; j++) {
        stdDev[j] = sqrt(stdDev[j] / dataset->count);
    }
}

void normalizeData(Dataset *dataset) {
    double mean[MAX_FEATURES] = {0};
    double stdDev[MAX_FEATURES] = {0};
    calculateStatistics(dataset, mean, stdDev);

    for (int i = 0; i < dataset->count; i++) {
        for (int j = 0; j < MAX_FEATURES - 1; j++) {
            if (stdDev[j] != 0) {
                dataset->data[i].features[j] = (dataset->data[i].features[j] - mean[j]) / stdDev[j];
            }
        }
    }
}

void printStatistics(double *mean, double *stdDev) {
    printf("Feature Statistics:\n");
    for (int i = 0; i < MAX_FEATURES - 1; i++) {
        printf("Feature %d: Mean = %.2f, Std Dev = %.2f\n", i, mean[i], stdDev[i]);
    }
}