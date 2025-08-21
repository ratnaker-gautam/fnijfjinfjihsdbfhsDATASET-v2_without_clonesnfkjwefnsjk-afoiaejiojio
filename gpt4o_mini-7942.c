//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap arr[j] and arr[j+1]
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        // Swap found minimum element with the first element
        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

long long measureTime(void (*sortFunction)(int[], int), int arr[], int n) {
    clock_t start, end;
    start = clock();
    sortFunction(arr, n);
    end = clock();
    return (long long)(end - start);
}

void generateRandomArray(int arr[], int n, int range) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % range;
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    const int arraySize = 1000; // Size of the array
    const int range = 100;      // Range of random numbers
    int arr[arraySize];         // Original array
    int arr_copy[arraySize];    // Copy of the array for sorting

    // Seed the random number generator
    srand(time(NULL));

    // Generate a random array
    generateRandomArray(arr, arraySize, range);
    
    // Measure time for Bubble Sort
    for (int i = 0; i < arraySize; i++) {
        arr_copy[i] = arr[i];
    }
    long long bubbleSortTime = measureTime(bubbleSort, arr_copy, arraySize);
    printf("Bubble Sort Time: %lld clock ticks\n", bubbleSortTime);
    
    // Measure time for Insertion Sort
    for (int i = 0; i < arraySize; i++) {
        arr_copy[i] = arr[i];
    }
    long long insertionSortTime = measureTime(insertionSort, arr_copy, arraySize);
    printf("Insertion Sort Time: %lld clock ticks\n", insertionSortTime);
    
    // Measure time for Selection Sort
    for (int i = 0; i < arraySize; i++) {
        arr_copy[i] = arr[i];
    }
    long long selectionSortTime = measureTime(selectionSort, arr_copy, arraySize);
    printf("Selection Sort Time: %lld clock ticks\n", selectionSortTime);
    
    return 0;
}