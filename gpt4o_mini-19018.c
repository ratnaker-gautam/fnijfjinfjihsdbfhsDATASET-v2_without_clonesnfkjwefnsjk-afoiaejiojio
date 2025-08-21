//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10000
#define NUM_TRIALS 5

// Bubble Sort Algorithm
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Insertion Sort Algorithm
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

// Quick Sort Algorithm
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = low - 1;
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

        quickSort(arr, low, i);
        quickSort(arr, i + 2, high);
    }
}

// Function to generate an array with random integers
void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000; // Random numbers between 0 and 9999
    }
}

// Function to copy an array
void copyArray(int source[], int destination[], int n) {
    for (int i = 0; i < n; i++) {
        destination[i] = source[i];
    }
}

// Function to benchmark sorting algorithms
void benchmarkSortingAlgorithms(int arr[], int n) {
    int originalArray[MAX_SIZE]; // For copying the original array for different sorting methods
    copyArray(arr, originalArray, n);

    clock_t start, end;

    // Benchmark Bubble Sort
    copyArray(originalArray, arr, n);
    start = clock();
    bubbleSort(arr, n);
    end = clock();
    printf("Bubble Sort Time for %d elements: %f seconds\n", n, (double)(end - start) / CLOCKS_PER_SEC);
    
    // Benchmark Insertion Sort
    copyArray(originalArray, arr, n);
    start = clock();
    insertionSort(arr, n);
    end = clock();
    printf("Insertion Sort Time for %d elements: %f seconds\n", n, (double)(end - start) / CLOCKS_PER_SEC);
    
    // Benchmark Quick Sort
    copyArray(originalArray, arr, n);
    start = clock();
    quickSort(arr, 0, n - 1);
    end = clock();
    printf("Quick Sort Time for %d elements: %f seconds\n", n, (double)(end - start) / CLOCKS_PER_SEC);
}

int main() {
    srand(time(NULL)); // Seed random number generator
    int arr[MAX_SIZE];

    printf("Sorting Algorithm Benchmarking\n");
    printf("-------------------------------------\n");
    
    // Benchmark with different sizes
    for (int size = 1000; size <= MAX_SIZE; size += 2000) {
        printf("Benchmarking with %d elements:\n", size);
        generateRandomArray(arr, size);
        benchmarkSortingAlgorithms(arr, size);
        printf("\n");
    }

    return 0;
}