//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 1000000

void populateArray(int *array, int size);
double calculateStandardDeviation(int *array, int size, double mean);
double calculateMean(int *array, int size);
void sortArray(int *array, int size);
void benchmarkSorting(int *array, int size);
void benchmarkStatisticCalculations(int *array, int size);

int main() {
    int *array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    // Populate array with random numbers
    populateArray(array, ARRAY_SIZE);

    // Benchmark sorting algorithm
    benchmarkSorting(array, ARRAY_SIZE);

    // Benchmark calculations of statistics
    benchmarkStatisticCalculations(array, ARRAY_SIZE);

    free(array);
    return EXIT_SUCCESS;
}

void populateArray(int *array, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

double calculateMean(int *array, int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum / size;
}

double calculateStandardDeviation(int *array, int size, double mean) {
    double sumSquaredDifferences = 0.0;
    for (int i = 0; i < size; i++) {
        double difference = array[i] - mean;
        sumSquaredDifferences += difference * difference;
    }
    return sqrt(sumSquaredDifferences / size);
}

void sortArray(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                // Swap
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void benchmarkSorting(int *array, int size) {
    clock_t start, end;
    double cpu_time_used;
    int *copyArray = (int *)malloc(size * sizeof(int));

    if (copyArray == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Copy original array for sorting benchmark
    for (int i = 0; i < size; i++) {
        copyArray[i] = array[i];
    }

    // Start timing
    start = clock();
    sortArray(copyArray, size);
    // Stop timing
    end = clock();

    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Sorting benchmark took %f seconds\n", cpu_time_used);

    free(copyArray);
}

void benchmarkStatisticCalculations(int *array, int size) {
    clock_t start, end;
    double cpu_time_used;

    // Start timing
    start = clock();
    double mean = calculateMean(array, size);
    double stddev = calculateStandardDeviation(array, size, mean);
    // Stop timing
    end = clock();

    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Mean: %f\n", mean);
    printf("Standard Deviation: %f\n", stddev);
    printf("Statistics calculation took %f seconds\n", cpu_time_used);
}