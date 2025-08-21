//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_DATA 1000
#define MAX_LINE_LENGTH 1024

typedef struct {
    double values[MAX_DATA];
    int count;
} DataSet;

void read_data(const char *filename, DataSet *data) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }
    
    char line[MAX_LINE_LENGTH];
    data->count = 0;

    while (fgets(line, sizeof(line), file) && data->count < MAX_DATA) {
        data->values[data->count++] = atof(line);
    }

    fclose(file);
}

double calculate_mean(DataSet *data) {
    double sum = 0.0;
    for (int i = 0; i < data->count; i++) {
        sum += data->values[i];
    }
    return sum / data->count;
}

double calculate_median(DataSet *data) {
    double sorted_data[MAX_DATA];
    memcpy(sorted_data, data->values, data->count * sizeof(double));
    
    for (int i = 0; i < data->count - 1; i++) {
        for (int j = 0; j < data->count - i - 1; j++) {
            if (sorted_data[j] > sorted_data[j + 1]) {
                double temp = sorted_data[j];
                sorted_data[j] = sorted_data[j + 1];
                sorted_data[j + 1] = temp;
            }
        }
    }

    if (data->count % 2 == 0) {
        return (sorted_data[data->count / 2 - 1] + sorted_data[data->count / 2]) / 2.0;
    } else {
        return sorted_data[data->count / 2];
    }
}

double calculate_standard_deviation(DataSet *data, double mean) {
    double sum = 0.0;
    for (int i = 0; i < data->count; i++) {
        sum += (data->values[i] - mean) * (data->values[i] - mean);
    }
    return sqrt(sum / data->count);
}

void find_outliers(DataSet *data, double mean, double stddev) {
    printf("Outliers (Z-score > 2):\n");
    for (int i = 0; i < data->count; i++) {
        double z_score = (data->values[i] - mean) / stddev;
        if (fabs(z_score) > 2) {
            printf("Value: %.2f, Z-score: %.2f\n", data->values[i], z_score);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <data_file.csv>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    DataSet data;
    read_data(argv[1], &data);

    double mean = calculate_mean(&data);
    double median = calculate_median(&data);
    double stddev = calculate_standard_deviation(&data, mean);

    printf("Data Statistics:\n");
    printf("Mean: %.2f\n", mean);
    printf("Median: %.2f\n", median);
    printf("Standard Deviation: %.2f\n", stddev);

    find_outliers(&data, mean, stddev);

    return 0;
}