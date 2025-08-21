//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 1000000

void fillArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr1[SIZE], arr2[SIZE], sum[SIZE];
    clock_t start, end;

    // Fill arrays with random integers
    fillArray(arr1, SIZE);
    fillArray(arr2, SIZE);

    // Start timer
    start = clock();

    // Add corresponding elements of the two arrays and store the result in a third array
    for (int i = 0; i < SIZE; i++) {
        sum[i] = arr1[i] + arr2[i];
    }

    // Stop timer
    end = clock();

    // Calculate time taken by the program
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    // Print the sum array
    printf("Sum array: ");
    printArray(sum, SIZE);

    // Print the time taken by the program
    printf("\nTime taken: %.6f seconds\n", time_taken);

    return 0;
}