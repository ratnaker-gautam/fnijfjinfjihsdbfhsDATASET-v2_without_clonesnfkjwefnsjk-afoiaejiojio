//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ARRAY_SIZE 100000
#define NUM_RUNS 5

void fillArray(int *arr, size_t size) {
    for (size_t i = 0; i < size; i++) {
        arr[i] = rand() % 1000; // Fill array with random numbers from 0 to 999
    }
}

void bubbleSort(int *arr, size_t size) {
    for (size_t i = 0; i < size - 1; i++) {
        for (size_t j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap arr[j] and arr[j + 1]
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void quickSort(int *arr, int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = (low - 1);

        for (int j = low; j < high; j++) {
            if (arr[j] < pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        int partitionIndex = i + 1;

        quickSort(arr, low, partitionIndex - 1);
        quickSort(arr, partitionIndex + 1, high);
    }
}

void measurePerformance(void (*sortFunc)(int *, size_t), const char *sortName) {
    int arr[ARRAY_SIZE];
    fillArray(arr, ARRAY_SIZE);
    
    clock_t start = clock();
    sortFunc(arr, ARRAY_SIZE);
    clock_t end = clock();
    
    double timeTaken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("%s took %f seconds\n", sortName, timeTaken);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    printf("Performance Measurement of Sorting Algorithms\n");
    printf("=============================================\n");

    for (int i = 0; i < NUM_RUNS; i++) {
        printf("Run %d:\n", i + 1);
        measurePerformance(bubbleSort, "Bubble Sort");
        measurePerformance(quickSort, "Quick Sort");
        printf("\n");
    }
    
    return 0;
}