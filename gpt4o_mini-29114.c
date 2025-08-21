//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define MAX_DATA_POINTS 1000

void write_data_to_file(const char *filename, double *data, int n);
void read_data_from_file(const char *filename, double *data, int *n);
void analyze_data(double *data, int n, double *average, double *max, double *min);

int main() {
    double data[MAX_DATA_POINTS];
    int n = 0;
    double average, max, min;

    const char *filename = "experiment_data.txt";

    // Generate mock data and write it to a file
    for (int i = 0; i < MAX_DATA_POINTS; i++) {
        data[i] = (double)(rand() % 100) + (double)(rand() % 100) / 100.0; // Random data between 0 and 100
    }
    write_data_to_file(filename, data, MAX_DATA_POINTS);

    // Read data from the file
    read_data_from_file(filename, data, &n);
    printf("Number of data points read: %d\n", n);

    // Analyze the data
    analyze_data(data, n, &average, &max, &min);

    // Output the results
    printf("Data Analysis Results:\n");
    printf("Average: %.2f\n", average);
    printf("Maximum: %.2f\n", max);
    printf("Minimum: %.2f\n", min);

    return 0;
}

void write_data_to_file(const char *filename, double *data, int n) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing\n");
        exit(1);
    }

    for (int i = 0; i < n; i++) {
        fprintf(file, "%.2f\n", data[i]);
    }

    fclose(file);
}

void read_data_from_file(const char *filename, double *data, int *n) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for reading\n");
        exit(1);
    }

    *n = 0;
    while (fscanf(file, "%lf", &data[*n]) != EOF && *n < MAX_DATA_POINTS) {
        (*n)++;
    }

    fclose(file);
}

void analyze_data(double *data, int n, double *average, double *max, double *min) {
    double sum = 0.0;
    *max = data[0];
    *min = data[0];

    for (int i = 0; i < n; i++) {
        sum += data[i];

        if (data[i] > *max) {
            *max = data[i];
        }
        if (data[i] < *min) {
            *min = data[i];
        }
    }

    *average = sum / n;
}