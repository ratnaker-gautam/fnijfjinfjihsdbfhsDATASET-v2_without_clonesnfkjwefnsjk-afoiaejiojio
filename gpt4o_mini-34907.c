//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

// Function to fill an array with random numbers
void fillArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100; // Random number between 0 and 99
    }
}

// Function to calculate the sum of an array
long long sumArray(int *array, int size) {
    long long sum = 0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum;
}

// Function to calculate the average of an array
double averageArray(int *array, int size) {
    long long sum = sumArray(array, size);
    return (double)sum / size;
}

// Function to calculate the maximum value in an array
int maxArray(int *array, int size) {
    int max = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }
    return max;
}

// Function to calculate the minimum value in an array
int minArray(int *array, int size) {
    int min = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] < min) {
            min = array[i];
        }
    }
    return min;
}

// Function to benchmark the performance of array operations
void benchmarkArrayOperations() {
    int *array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    fillArray(array, ARRAY_SIZE);

    clock_t start, end;
    
    // Benchmarking sum
    start = clock();
    long long sum = sumArray(array, ARRAY_SIZE);
    end = clock();
    double time_sum = (double)(end - start) / CLOCKS_PER_SEC;

    // Benchmarking average
    start = clock();
    double average = averageArray(array, ARRAY_SIZE);
    end = clock();
    double time_avg = (double)(end - start) / CLOCKS_PER_SEC;

    // Benchmarking max
    start = clock();
    int max = maxArray(array, ARRAY_SIZE);
    end = clock();
    double time_max = (double)(end - start) / CLOCKS_PER_SEC;

    // Benchmarking min
    start = clock();
    int min = minArray(array, ARRAY_SIZE);
    end = clock();
    double time_min = (double)(end - start) / CLOCKS_PER_SEC;

    // Output results
    printf("Array Size: %d\n", ARRAY_SIZE);
    printf("Sum: %lld, Time: %f seconds\n", sum, time_sum);
    printf("Average: %f, Time: %f seconds\n", average, time_avg);
    printf("Max: %d, Time: %f seconds\n", max, time_max);
    printf("Min: %d, Time: %f seconds\n", min, time_min);

    free(array);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    benchmarkArrayOperations();
    return 0;
}