//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

// Function to fill an array with random integers
void fill_array(int *array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

// Function to compute the sum of the elements in an array
long long compute_sum(const int *array, size_t size) {
    long long sum = 0;
    for (size_t i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum;
}

// Function to compute the average of the elements in an array
double compute_average(const int *array, size_t size) {
    long long sum = compute_sum(array, size);
    return (double)sum / size;
}

// Function to find the maximum value in the array
int compute_max(const int *array, size_t size) {
    int max_value = array[0];
    for (size_t i = 1; i < size; i++) {
        if (array[i] > max_value) {
            max_value = array[i];
        }
    }
    return max_value;
}

// Function to find the minimum value in the array
int compute_min(const int *array, size_t size) {
    int min_value = array[0];
    for (size_t i = 1; i < size; i++) {
        if (array[i] < min_value) {
            min_value = array[i];
        }
    }
    return min_value;
}

// Function for benchmarking different operations on an int array
void benchmark() {
    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    fill_array(array, ARRAY_SIZE);
    
    clock_t start, end;
    double cpu_time_used;

    // Benchmarking sum
    start = clock();
    long long sum = compute_sum(array, ARRAY_SIZE);
    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Sum: %lld, Time elapsed: %f seconds\n", sum, cpu_time_used);

    // Benchmarking average
    start = clock();
    double average = compute_average(array, ARRAY_SIZE);
    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Average: %f, Time elapsed: %f seconds\n", average, cpu_time_used);

    // Benchmarking max
    start = clock();
    int max_value = compute_max(array, ARRAY_SIZE);
    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Max: %d, Time elapsed: %f seconds\n", max_value, cpu_time_used);

    // Benchmarking min
    start = clock();
    int min_value = compute_min(array, ARRAY_SIZE);
    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Min: %d, Time elapsed: %f seconds\n", min_value, cpu_time_used);

    free(array);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    printf("Benchmarking Integer Array Operations:\n");
    benchmark();

    return 0;
}