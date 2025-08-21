//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10000

// Function prototypes
void bubbleSort(int arr[], int n);
void quickSort(int arr[], int low, int high);
int partition(int arr[], int low, int high);
void generateRandomArray(int arr[], int size);
void printArray(int arr[], int size);
double measureExecutionTime(void (*sortFunc)(int[], int), int arr[], int size);

int main() {
    srand(time(NULL)); // Seed the random number generator
    int arr1[SIZE], arr2[SIZE]; // Create two arrays for sorting

    // Generate a random array
    generateRandomArray(arr1, SIZE);
    // Copy the original array to another for comparison
    for (int i = 0; i < SIZE; i++) {
        arr2[i] = arr1[i];
    }

    // Measure and display execution time for Bubble Sort
    double bubbleTime = measureExecutionTime(bubbleSort, arr1, SIZE);
    printf("Bubble Sort Execution Time for %d elements: %f seconds\n", SIZE, bubbleTime);

    // Measure and display execution time for Quick Sort
    double quickTime = measureExecutionTime(quickSort, arr2, SIZE);
    printf("Quick Sort Execution Time for %d elements: %f seconds\n", SIZE, quickTime);

    return 0;
}

// Function to generate a random array
void generateRandomArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 10000; // Random numbers between 0 and 9999
    }
}

// Bubble Sort implementation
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

// Quick Sort implementation
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high); // Partitioning index
        quickSort(arr, low, pi - 1);       // Recursively sort elements before partition
        quickSort(arr, pi + 1, high);      // Recursively sort elements after partition
    }
}

// Helper function for Quick Sort to partition the array
int partition(int arr[], int low, int high) {
    int pivot = arr[high]; // pivot
    int i = (low - 1);      // Index of smaller element
    for (int j = low; j < high; j++) {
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
    return i + 1;
}

// Function to measure execution time
double measureExecutionTime(void (*sortFunc)(int[], int), int arr[], int size) {
    clock_t start = clock();        // Start clock
    sortFunc(arr, size);            // Call the sorting function
    clock_t end = clock();          // End clock
    return ((double)(end - start)) / CLOCKS_PER_SEC; // Calculate elapsed time
}

// Print the array (for debugging)
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}