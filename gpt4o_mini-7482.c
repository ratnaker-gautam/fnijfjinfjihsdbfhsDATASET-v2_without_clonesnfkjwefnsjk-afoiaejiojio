//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100000
#define ITERATIONS 1000

// Function Declarations
void initializeArray(int *array, int size);
void bubbleSort(int *array, int size);
void quickSort(int *array, int low, int high);
int partition(int *array, int low, int high);
void swap(int *a, int *b);
double benchmarkSorting(void (*sortFunc)(int *, int), int *array, int size);
void printArray(int *array, int size);

int main() {
    int array[ARRAY_SIZE];
    double bubbleSortTime, quickSortTime;

    // Initialize random number generator
    srand(time(NULL));

    // Initialize the array
    initializeArray(array, ARRAY_SIZE);

    // Benchmark Bubble Sort
    bubbleSortTime = benchmarkSorting(bubbleSort, array, ARRAY_SIZE);
    printf("Bubble Sort Time: %.6f seconds\n", bubbleSortTime);

    // Initialize the array again for a fair comparison
    initializeArray(array, ARRAY_SIZE);

    // Benchmark Quick Sort
    quickSortTime = benchmarkSorting(quickSort, array, ARRAY_SIZE);
    printf("Quick Sort Time: %.6f seconds\n", quickSortTime);

    return 0;
}

// Function to initialize the array with random integers
void initializeArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 10000; // Random integers between 0 and 9999
    }
}

// Function to perform Bubble Sort
void bubbleSort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                swap(&array[j], &array[j + 1]);
            }
        }
    }
}

// Function to perform Quick Sort
void quickSort(int *array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quickSort(array, low, pi - 1);
        quickSort(array, pi + 1, high);
    }
}

// Partition function used in Quick Sort
int partition(int *array, int low, int high) {
    int pivot = array[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (array[j] < pivot) {
            i++;
            swap(&array[i], &array[j]);
        }
    }
    swap(&array[i + 1], &array[high]);
    return (i + 1);
}

// Function to swap two integers
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to benchmark sorting algorithms
double benchmarkSorting(void (*sortFunc)(int *, int), int *array, int size) {
    clock_t start, end;
    // Repeat sorting multiple times for a more accurate measure
    for (int i = 0; i < ITERATIONS; i++) {
        // Create a copy of the array for each iteration
        int *copy = malloc(size * sizeof(int));
        for (int j = 0; j < size; j++) {
            copy[j] = array[j];
        }

        // Start the clock
        start = clock();
        sortFunc(copy, size);
        end = clock();

        // Free the copied array
        free(copy);
    }
    // Calculate total time taken
    return (double)(end - start) / CLOCKS_PER_SEC / ITERATIONS;
}

// Function to print the array (for debugging purposes)
void printArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}