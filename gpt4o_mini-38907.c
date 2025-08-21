//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

void bubbleSort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap arr[j] and arr[j+1]
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1); // Index of smaller element
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            // Swap arr[i] and arr[j]
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    // Swap arr[i + 1] and arr[high] (or pivot)
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return (i + 1);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void generateRandomArray(int arr[], int size) {
    for (int i = 0; i < size; ++i) {
        arr[i] = rand() % 10000; // Random numbers between 0 and 9999
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

double measureTime(void (*sortFunction)(int[], int), int arr[], int size) {
    clock_t start, end;
    start = clock();
    sortFunction(arr, size);
    end = clock();
    return ((double)(end - start)) / CLOCKS_PER_SEC;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    int arr1[ARRAY_SIZE];
    int arr2[ARRAY_SIZE];

    generateRandomArray(arr1, ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr2[i] = arr1[i]; // Copy array for the second sort
    }

    printf("Benchmarking Bubble Sort:\n");
    double bubbleSortTime = measureTime(bubbleSort, arr1, ARRAY_SIZE);
    printf("Time taken by Bubble Sort: %f seconds\n", bubbleSortTime);
    
    printf("Benchmarking Quick Sort:\n");
    double quickSortTime = measureTime(quickSort, arr2, ARRAY_SIZE);
    printf("Time taken by Quick Sort: %f seconds\n", quickSortTime);

    return 0;
}