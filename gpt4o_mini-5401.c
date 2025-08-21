//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 1000000

void fill_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000; // Fill with random numbers
    }
}

double calculate_average(int *array, int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum / size;
}

double calculate_standard_deviation(int *array, int size, double mean) {
    double sum_deviation = 0.0;
    for (int i = 0; i < size; i++) {
        sum_deviation += (array[i] - mean) * (array[i] - mean);
    }
    return sqrt(sum_deviation / size);
}

void bubble_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void benchmark_sorting() {
    int *data = (int *)malloc(ARRAY_SIZE * sizeof(int));
    
    if (data == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    fill_array(data, ARRAY_SIZE);

    clock_t start_time = clock();
    bubble_sort(data, ARRAY_SIZE);
    clock_t end_time = clock();

    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Time taken to sort %d elements using Bubble Sort: %f seconds\n", ARRAY_SIZE, time_taken);

    free(data);
}

void benchmark_statistics() {
    int *data = (int *)malloc(ARRAY_SIZE * sizeof(int));
    
    if (data == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    fill_array(data, ARRAY_SIZE);

    clock_t start_time = clock();
    double mean = calculate_average(data, ARRAY_SIZE);
    double stddev = calculate_standard_deviation(data, ARRAY_SIZE, mean);
    clock_t end_time = clock();

    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Time taken to calculate statistics of %d elements: %f seconds\n", ARRAY_SIZE, time_taken);
    printf("Mean: %f, Standard Deviation: %f\n", mean, stddev);

    free(data);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    printf("Benchmarking sorting algorithm and statistical functions...\n");
    benchmark_sorting();
    benchmark_statistics();

    printf("Benchmarking complete.\n");
    return 0;
}