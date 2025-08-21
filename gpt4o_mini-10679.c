//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void bubbleSort(int arr[], int n);
void selectionSort(int arr[], int n);
void insertionSort(int arr[], int n);
void generateRandomArray(int arr[], int n);
void printArray(int arr[], int n);
double benchmarkSort(void (*sortFunc)(int[], int), int arr[], int n);

#define ARRAY_SIZE 1000

int main() {
    srand(time(NULL)); // Seed for randomness

    int arr1[ARRAY_SIZE], arr2[ARRAY_SIZE], arr3[ARRAY_SIZE];
    
    // Fill arrays with random integers
    generateRandomArray(arr1, ARRAY_SIZE);
    generateRandomArray(arr2, ARRAY_SIZE);
    generateRandomArray(arr3, ARRAY_SIZE);

    printf("Benchmarking sorting algorithms for an array of size %d:\n", ARRAY_SIZE);

    // Measuring bubble sort
    double bubbleTime = benchmarkSort(bubbleSort, arr1, ARRAY_SIZE);
    printf("Bubble Sort Time: %.6f seconds\n", bubbleTime);

    // Measuring selection sort
    double selectionTime = benchmarkSort(selectionSort, arr2, ARRAY_SIZE);
    printf("Selection Sort Time: %.6f seconds\n", selectionTime);

    // Measuring insertion sort
    double insertionTime = benchmarkSort(insertionSort, arr3, ARRAY_SIZE);
    printf("Insertion Sort Time: %.6f seconds\n", insertionTime);

    return 0;
}

// Sort using bubble sort algorithm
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

// Sort using selection sort algorithm
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        // Swap arr[minIdx] and arr[i]
        int temp = arr[minIdx];
        arr[minIdx] = arr[i];
        arr[i] = temp;
    }
}

// Sort using insertion sort algorithm
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// Generate an array of random integers
void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000; // Random numbers between 0 and 9999
    }
}

// Print the contents of the array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Benchmark a sorting algorithm
double benchmarkSort(void (*sortFunc)(int[], int), int arr[], int n) {
    clock_t start, end;
    
    start = clock(); // Start timing
    sortFunc(arr, n); // Call the sorting function
    end = clock(); // End timing
    
    return ((double)(end - start)) / CLOCKS_PER_SEC; // Return elapsed time in seconds
}