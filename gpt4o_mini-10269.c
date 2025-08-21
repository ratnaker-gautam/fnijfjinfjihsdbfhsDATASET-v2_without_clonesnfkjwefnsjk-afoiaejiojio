//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: beginner-friendly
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

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        // Swap the found minimum element with the first element
        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    
    for (int j = low; j <= high - 1; j++) {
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
    
    return (i + 1);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000;  // Random number between 0 and 999
    }
}

void copyArray(int src[], int dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

int main() {
    const int ARRAY_SIZE = 1000;  // Change this value for different array sizes
    int arr[ARRAY_SIZE], arrCopy[ARRAY_SIZE];

    srand(time(NULL));  // Seed the random number generator
    generateRandomArray(arr, ARRAY_SIZE);

    // Benchmark Bubble Sort
    copyArray(arr, arrCopy, ARRAY_SIZE);
    clock_t start = clock();
    bubbleSort(arrCopy, ARRAY_SIZE);
    clock_t end = clock();
    double bubbleSortTime = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Bubble Sort took %f seconds\n", bubbleSortTime);

    // Benchmark Selection Sort
    copyArray(arr, arrCopy, ARRAY_SIZE);
    start = clock();
    selectionSort(arrCopy, ARRAY_SIZE);
    end = clock();
    double selectionSortTime = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Selection Sort took %f seconds\n", selectionSortTime);

    // Benchmark Quick Sort
    copyArray(arr, arrCopy, ARRAY_SIZE);
    start = clock();
    quickSort(arrCopy, 0, ARRAY_SIZE - 1);
    end = clock();
    double quickSortTime = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Quick Sort took %f seconds\n", quickSortTime);

    return 0;
}