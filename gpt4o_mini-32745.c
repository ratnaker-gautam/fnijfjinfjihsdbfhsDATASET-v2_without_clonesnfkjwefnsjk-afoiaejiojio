//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10000  // Size of the array to be sorted
#define MAX_VALUE 100000  // Max value for random numbers

// Function prototypes
void bubbleSort(int arr[], int n);
void quickSort(int arr[], int low, int high);
int partition(int arr[], int low, int high);
void generateRandomArray(int arr[], int size);
void printArray(int arr[], int size);
void benchmarkSort(void (*sortFunc)(int[], int), int arr[], const char* sortName);

int main() {
    // Behold, the array of chaos and calamity!
    int arr[SIZE];

    // Generate a random array to sort and measure our sorting algorithms
    generateRandomArray(arr, SIZE);

    // Let's start the show with our benchmark!
    printf("Starting Benchmark for Sorting Algorithms...\n");

    // Benchmark Bubble Sort
    benchmarkSort(bubbleSort, arr, "Bubble Sort");

    // Generate a new random array for the next sort
    generateRandomArray(arr, SIZE);
    
    // Benchmark Quick Sort
    benchmarkSort(quickSort, arr, "Quick Sort");

    printf("Benchmark Complete! Hope you enjoyed the ride.\n");
    return 0;
}

// Function to perform Bubble Sort
void bubbleSort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n-1; i++) {
        for (j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                // The Bubble of Happiness: Swap the numbers
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

// Function to perform Quick Sort
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        // Recursively sort the elements before and after partition
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Partition function for Quick Sort
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    int j;

    for (j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            // The Dance of the Elements: Swap
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    // Final swap to put pivot in place
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return (i + 1);
}

// Function to generate an array of random numbers
void generateRandomArray(int arr[], int size) {
    srand(time(NULL));  // Seed the random number generator
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_VALUE;  // Fill with random values
    }
}

// Function to print an array (Optional, if you'd like to see!)
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Benchmarking function to time and run the sorting algorithms
void benchmarkSort(void (*sortFunc)(int[], int), int arr[], const char* sortName) {
    int tempArr[SIZE];  // Create a temp array to preserve the original
    for (int i = 0; i < SIZE; i++) {
        tempArr[i] = arr[i];  // Copying original array for sorting
    }

    clock_t start = clock();  // Start timing
    sortFunc(tempArr, SIZE);  // Run the sorting function
    clock_t end = clock();    // End timing

    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;  // Calculate time
    printf("%s took %f seconds to sort an array of %d elements.\n", sortName, time_spent, SIZE);
}