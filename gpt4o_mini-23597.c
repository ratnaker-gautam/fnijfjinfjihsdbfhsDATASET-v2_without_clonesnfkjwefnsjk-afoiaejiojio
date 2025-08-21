//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATA_POINTS 1000
#define MAX_FEATURES 10
#define MAX_LABEL_LENGTH 20
#define MAX_LINE_LENGTH 256

typedef struct {
    char label[MAX_LABEL_LENGTH];
    double features[MAX_FEATURES];
} DataPoint;

int load_dataset(const char *filename, DataPoint *data, int *data_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        return -1;
    }

    *data_count = 0;
    while (fgets(data[*data_count].label, sizeof(data[*data_count].label), file)) {
        char line[MAX_LINE_LENGTH];
        if (fgets(line, sizeof(line), file)) {
            char *token = strtok(line, ",");
            int feature_index = 0;
            while (token != NULL && feature_index < MAX_FEATURES) {
                data[*data_count].features[feature_index++] = atof(token);
                token = strtok(NULL, ",");
            }
            (*data_count)++;
        }
    }

    fclose(file);
    return 0;
}

void calculate_mean_std(const DataPoint *data, int data_count, double *mean, double *stddev) {
    double sum[MAX_FEATURES] = {0};
    double sum_sq[MAX_FEATURES] = {0};
    
    for (int i = 0; i < data_count; i++) {
        for (int j = 0; j < MAX_FEATURES; j++) {
            sum[j] += data[i].features[j];
            sum_sq[j] += data[i].features[j] * data[i].features[j];
        }
    }

    for (int j = 0; j < MAX_FEATURES; j++) {
        mean[j] = sum[j] / data_count;
        stddev[j] = sqrt((sum_sq[j] / data_count) - (mean[j] * mean[j]));
    }
}

void print_report(const double *mean, const double *stddev) {
    printf("Statistical Report:\n");
    for (int i = 0; i < MAX_FEATURES; i++) {
        printf("Feature %d - Mean: %.2f, Std Dev: %.2f\n", i + 1, mean[i], stddev[i]);
    }
}

void visualize_data(const DataPoint *data, int data_count) {
    printf("\nData Visualization:\n");
    for (int i = 0; i < data_count; i++) {
        printf("Data Point %d (%s): ", i + 1, data[i].label);
        for (int j = 0; j < MAX_FEATURES; j++) {
            printf("%.2f ", data[i].features[j]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <data_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    DataPoint data[MAX_DATA_POINTS];
    int data_count = 0;

    if (load_dataset(argv[1], data, &data_count) != 0) {
        return EXIT_FAILURE;
    }

    double mean[MAX_FEATURES] = {0};
    double stddev[MAX_FEATURES] = {0};

    calculate_mean_std(data, data_count, mean, stddev);
    print_report(mean, stddev);
    visualize_data(data, data_count);

    return EXIT_SUCCESS;
}