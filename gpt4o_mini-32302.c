//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100000

// Function declaration for sorting algorithms
void bubbleSort(int arr[], int n);
void insertionSort(int arr[], int n);
void selectionSort(int arr[], int n);
void generateRandomArray(int arr[], int size);
void printArray(int arr[], int size);
double benchmark(void (*sortFunc)(int[], int), int arr[], int size);

int main() {
    srand(time(NULL)); // Seed for random number generation

    int arr[ARRAY_SIZE]; // Array to hold data
    generateRandomArray(arr, ARRAY_SIZE); // Filling array with random values

    // Benchmark Bubble Sort
    double bubbleSortTime = benchmark(bubbleSort, arr, ARRAY_SIZE);
    printf("Bubble Sort Time: %f seconds\n", bubbleSortTime);

    generateRandomArray(arr, ARRAY_SIZE); // Regenerate random data

    // Benchmark Insertion Sort
    double insertionSortTime = benchmark(insertionSort, arr, ARRAY_SIZE);
    printf("Insertion Sort Time: %f seconds\n", insertionSortTime);

    generateRandomArray(arr, ARRAY_SIZE); // Regenerate random data

    // Benchmark Selection Sort
    double selectionSortTime = benchmark(selectionSort, arr, ARRAY_SIZE);
    printf("Selection Sort Time: %f seconds\n", selectionSortTime);

    return 0;
}

// Function for Bubble Sort algorithm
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

// Function for Insertion Sort algorithm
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

// Function for Selection Sort algorithm
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        int temp = arr[minIndex];
        arr[minIndex] = arr[i];
        arr[i] = temp;
    }
}

// Function to generate a random array
void generateRandomArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100000; // Random numbers between 0 and 99999
    }
}

// Function to print array (useful for debugging)
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Benchmarking function
double benchmark(void (*sortFunc)(int[], int), int arr[], int size) {
    int *arrCopy = malloc(size * sizeof(int));
    if (arrCopy == NULL) {
        perror("Failed to allocate memory for array copy");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < size; i++) {
        arrCopy[i] = arr[i];
    }

    clock_t start = clock(); // Start timer
    sortFunc(arrCopy, size); // Execute sort function
    clock_t end = clock();   // End timer

    free(arrCopy); // Free allocated memory
    return (double)(end - start) / CLOCKS_PER_SEC; // Return elapsed time
}