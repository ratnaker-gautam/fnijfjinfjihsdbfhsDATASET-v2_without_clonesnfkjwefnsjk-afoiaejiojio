//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

void fillArray(int *arr, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Fill with random numbers [0-99]
    }
}

int sumArray(const int *arr, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

void printArray(const int *arr, int size) {
    printf("Array Elements:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int findMaxValue(const int *arr, int size) {
    int maxVal = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }
    return maxVal;
}

int findMinValue(const int *arr, int size) {
    int minVal = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < minVal) {
            minVal = arr[i];
        }
    }
    return minVal;
}

void specialOperations(int *arr, int size) {
    int sum = sumArray(arr, size);
    int max = findMaxValue(arr, size);
    int min = findMinValue(arr, size);

    printf("Yay! Operations complete!\n");
    printf("Total Sum: %d\n", sum);
    printf("Maximum Value: %d\n", max);
    printf("Minimum Value: %d\n", min);
}

int main() {
    int *arr = (int *)malloc(ARRAY_SIZE * sizeof(int)); // Allocate memory dynamically

    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed! Oh no!\n");
        return 1; // Exit if allocation fails
    }

    printf("Welcome to the Happy Array Program!\n");
    
    fillArray(arr, ARRAY_SIZE);
    printArray(arr, ARRAY_SIZE);
    specialOperations(arr, ARRAY_SIZE);

    free(arr); // Freeing allocated memory
    printf("Memory freed successfully! Hooray!\n");

    return 0; // Program completed successfully!
}