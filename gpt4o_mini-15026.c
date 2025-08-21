//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

// Function prototypes
void bubbleSort(int arr[], int n);
void quickSort(int arr[], int low, int high);
int partition(int arr[], int low, int high);
void printArray(int arr[], int size);
void generateRandomArray(int arr[], int size);

int main() {
    int arr1[ARRAY_SIZE];
    int arr2[ARRAY_SIZE];
    
    // Generate random array
    generateRandomArray(arr1, ARRAY_SIZE);
    
    // Copy the array for the Quick Sort
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr2[i] = arr1[i];
    }

    // Start benchmarking Bubble Sort
    clock_t start_time = clock();
    bubbleSort(arr1, ARRAY_SIZE);
    clock_t end_time = clock();
    double bubble_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("Bubble Sort took: %f seconds\n", bubble_time);

    // Start benchmarking Quick Sort
    start_time = clock();
    quickSort(arr2, 0, ARRAY_SIZE - 1);
    end_time = clock();
    double quick_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("Quick Sort took: %f seconds\n", quick_time);

    // Ensure the arrays are sorted
    // Uncomment for debugging
    // printArray(arr1, ARRAY_SIZE);
    // printArray(arr2, ARRAY_SIZE);

    return 0;
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high]; // pivot
    int i = (low - 1); // Index of smaller element

    for (int j = low; j < high; j++) {
        // If current element is smaller than or equal to pivot
        if (arr[j] <= pivot) {
            i++; // increment index of smaller element
            // Swap
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    // Swap pivot with the element at i+1
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    
    return i + 1;
}

void generateRandomArray(int arr[], int size) {
    srand(time(0)); // Seed for random generator
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 10000; // Random numbers between 0 and 9999
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}