//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000 // Size of the array for benchmarking

// Function to initialize an array with random integers
void initialize_array(int *array, int size) {
    for(int i = 0; i < size; i++) {
        array[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

// Function to sum the elements of the array
long long sum_array(int *array, int size) {
    long long sum = 0;
    for(int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum;
}

// Function to find the maximum element in the array
int max_array(int *array, int size) {
    int max = array[0];
    for(int i = 1; i < size; i++) {
        if(array[i] > max) {
            max = array[i];
        }
    }
    return max;
}

// Function to find the minimum element in the array
int min_array(int *array, int size) {
    int min = array[0];
    for(int i = 1; i < size; i++) {
        if(array[i] < min) {
            min = array[i];
        }
    }
    return min;
}

// Function to measure the time taken by a function to execute
double measure_time(void (*func)(int *, int), int *array, int size) {
    clock_t start = clock();
    func(array, size);
    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC;
}

int main() {
    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if(array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    srand(time(NULL)); // Seed the random number generator
    initialize_array(array, ARRAY_SIZE);

    // Benchmarking the sum function
    double sum_time = measure_time((void (*)(int*, int))sum_array, array, ARRAY_SIZE);
    printf("Time taken to sum the array: %f seconds\n", sum_time);

    // Benchmarking the max function
    double max_time = measure_time((void (*)(int*, int))max_array, array, ARRAY_SIZE);
    printf("Time taken to find the maximum element: %f seconds\n", max_time);

    // Benchmarking the min function
    double min_time = measure_time((void (*)(int*, int))min_array, array, ARRAY_SIZE);
    printf("Time taken to find the minimum element: %f seconds\n", min_time);

    // Clean up
    free(array);
    return EXIT_SUCCESS;
}