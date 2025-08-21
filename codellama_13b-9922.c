//Code Llama-13B DATASET v1.0 Category: Benchmarking ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Benchmarking example program
int main() {
    // Set the number of iterations for the benchmark
    int n = 1000000;

    // Set the seed for the random number generator
    srand(time(NULL));

    // Define the array of numbers to be sorted
    int arr[n];

    // Initialize the array with random numbers
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000;
    }

    // Print the initial array
    printf("Initial array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Start the timer
    clock_t start = clock();

    // Sort the array using the bubble sort algorithm
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // Stop the timer
    clock_t end = clock();

    // Print the sorted array
    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Print the time elapsed
    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time elapsed: %.3f seconds\n", elapsed);

    return 0;
}