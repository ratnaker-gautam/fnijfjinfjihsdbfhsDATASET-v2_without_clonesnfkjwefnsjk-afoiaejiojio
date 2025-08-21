//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10000

// Function Declarations
void fillArray(int arr[], int size);
double benchmarkSort(void (*sortFunc)(int[], int), int arr[], int size);
void bubbleSort(int arr[], int size);
void quickSort(int arr[], int low, int high);
void swap(int *a, int *b);
int partition(int arr[], int low, int high);
void printArray(int arr[], int size);

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create and fill an array with random numbers
    int array[SIZE];
    fillArray(array, SIZE);

    // Print the original array
    printf("Original Array:\n");
    printArray(array, SIZE);
    
    // Create a copy of the array for each sort to ensure same input
    int arrayBubble[SIZE];
    int arrayQuick[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arrayBubble[i] = array[i];
        arrayQuick[i] = array[i];
    }

    // Benchmark Bubble Sort
    double bubbleTime = benchmarkSort(bubbleSort, arrayBubble, SIZE);
    printf("\nBubble Sort Time: %.6f seconds\n", bubbleTime);

    // Benchmark Quick Sort
    double quickTime = benchmarkSort(quickSort, arrayQuick, SIZE);
    printf("Quick Sort Time: %.6f seconds\n", quickTime);

    return 0;
}

// Fill an array with random integers
void fillArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 10000; // Random numbers from 0 to 9999
    }
}

// Benchmarking function
double benchmarkSort(void (*sortFunc)(int[], int), int arr[], int size) {
    clock_t start, end;
    start = clock();

    sortFunc(arr, size); // Call the sorting function

    end = clock();
    return ((double)(end - start)) / CLOCKS_PER_SEC; // Calculate elapsed time
}

// Bubble Sort implementation
void bubbleSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]); // Swap if the current element is greater
            }
        }
    }
}

// Quick Sort implementation
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);  // Partitioning index

        quickSort(arr, low, pi - 1);  // Sort elements before partition
        quickSort(arr, pi + 1, high); // Sort elements after partition
    }
}

// Swap helper function
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Partition function for Quick Sort
int partition(int arr[], int low, int high) {
    int pivot = arr[high]; // Pivot element
    int i = (low - 1);     // Index of smaller element

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;    // Increment index of smaller element
            swap(&arr[i], &arr[j]); // Swap
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

// Print the contents of an array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}