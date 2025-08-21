//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define BUFFER_SIZE 1024
#define MAX_ITERATIONS 100000

// Function prototypes
void generate_random_data(double *data, int size);
void compute_statistics(double *data, int size, double *mean, double *variance);
void write_results_to_file(const char *filename, double mean, double variance);
void shuffle_and_compute(double *data, int size, const char *output_file);

int main(int argc, char *argv[]) {
    clock_t start_time, end_time;
    double *data;
    double mean, variance;
    const char *output_file = "results.txt";

    // Validate command-line arguments
    if (argc > 1) {
        output_file = argv[1];
    }

    // Allocate memory for data
    data = (double*)malloc(BUFFER_SIZE * sizeof(double));
    if (data == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return -1;
    }

    // Generate random data
    generate_random_data(data, BUFFER_SIZE);

    // Record start time
    start_time = clock();

    // Compute statistics
    compute_statistics(data, BUFFER_SIZE, &mean, &variance);
    
    // Shuffle and compute again
    shuffle_and_compute(data, BUFFER_SIZE, output_file);

    // Record end time
    end_time = clock();

    // Write results to file
    write_results_to_file(output_file, mean, variance);

    // Report timing
    double elapsed_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Elapsed time: %.4f seconds\n", elapsed_time);

    // Free allocated memory
    free(data);
    return 0;
}

void generate_random_data(double *data, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        data[i] = (double)rand() / RAND_MAX * 100.0; // Range 0-100
    }
}

void compute_statistics(double *data, int size, double *mean, double *variance) {
    double sum = 0.0, sum_squared = 0.0;

    for (int i = 0; i < size; i++) {
        sum += data[i];
        sum_squared += data[i] * data[i];
    }

    *mean = sum / size;
    *variance = (sum_squared / size) - (*mean * *mean);
}

void write_results_to_file(const char *filename, double mean, double variance) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing!\n");
        exit(EXIT_FAILURE);
    }
    
    fprintf(file, "Mean: %.2f\n", mean);
    fprintf(file, "Variance: %.2f\n", variance);
    fclose(file);
}

void shuffle_and_compute(double *data, int size, const char *output_file) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        double temp = data[i];
        data[i] = data[j];
        data[j] = temp;
    }

    double mean, variance;
    compute_statistics(data, size, &mean, &variance);
    printf("Shuffled Mean: %.2f, Shuffled Variance: %.2f\n", mean, variance);
}