//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to perform Bubble Sort
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                // Swap arr[j] and arr[j+1]
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

// Function to perform Selection Sort
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        int min_idx = i;
        for (int j = i+1; j < n; j++) {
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

// Function to perform Insertion Sort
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

// Function to generate an array of random integers
void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000; // Random integers between 0 and 9999
    }
}

// Function to print an array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to benchmark sorting algorithms
void benchmarkSortingAlgorithm(void (*sortFunc)(int*, int), int arr[], int n, const char* sortName) {
    // Clone the original array to avoid sorting the same data
    int* arrCopy = malloc(n * sizeof(int));
    if (arrCopy == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return;
    }
    
    for (int i = 0; i < n; i++) {
        arrCopy[i] = arr[i];
    }

    clock_t start = clock();
    sortFunc(arrCopy, n);
    clock_t end = clock();

    double timeSpent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("%s took %f seconds to execute.\n", sortName, timeSpent);

    free(arrCopy);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    int n = 1000; // Size of the array to sort
    int* arr = malloc(n * sizeof(int));
    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    generateRandomArray(arr, n);
    
    printf("Benchmarking sorting algorithms:\n");
    
    benchmarkSortingAlgorithm(bubbleSort, arr, n, "Bubble Sort");
    benchmarkSortingAlgorithm(selectionSort, arr, n, "Selection Sort");
    benchmarkSortingAlgorithm(insertionSort, arr, n, "Insertion Sort");
    
    free(arr);
    return EXIT_SUCCESS;
}