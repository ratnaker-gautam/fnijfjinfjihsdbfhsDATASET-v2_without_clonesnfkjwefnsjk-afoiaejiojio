//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to perform a simple calculation
void performCalculations(int limit) {
    double sum = 0.0;
    for (int i = 1; i <= limit; i++) {
        sum += sqrt(i);
    }
    printf("Sum of square roots up to %d: %f\n", limit, sum);
}

// Function to sort an array using Bubble Sort
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap arr[j] and arr[j + 1]
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function to generate random numbers
void generateRandomNumbers(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000; // Random numbers between 0 and 999
    }
}

// Main Benchmarking Program
int main() {
    const int ARRAY_SIZE = 10000; // Size of the array to sort
    const int CALCULATION_LIMIT = 10000; // Limit for calculations
    int *arr = (int *)malloc(ARRAY_SIZE * sizeof(int));

    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    // Seed random number generator
    srand(time(NULL));

    // Measure time for array generation
    clock_t startGen = clock();
    generateRandomNumbers(arr, ARRAY_SIZE);
    clock_t endGen = clock();
    double timeGen = (double)(endGen - startGen) / CLOCKS_PER_SEC;
    printf("Time taken to generate %d random numbers: %f seconds\n", ARRAY_SIZE, timeGen);

    // Measure time for sorting the array
    clock_t startSort = clock();
    bubbleSort(arr, ARRAY_SIZE);
    clock_t endSort = clock();
    double timeSort = (double)(endSort - startSort) / CLOCKS_PER_SEC;
    printf("Time taken to sort %d numbers: %f seconds\n", ARRAY_SIZE, timeSort);

    // Measure time for calculations
    clock_t startCalc = clock();
    performCalculations(CALCULATION_LIMIT);
    clock_t endCalc = clock();
    double timeCalc = (double)(endCalc - startCalc) / CLOCKS_PER_SEC;
    printf("Time taken to perform calculations up to %d: %f seconds\n", CALCULATION_LIMIT, timeCalc);

    // Free allocated memory
    free(arr);

    return EXIT_SUCCESS;
}