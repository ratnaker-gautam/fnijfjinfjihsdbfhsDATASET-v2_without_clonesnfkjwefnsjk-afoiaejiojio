//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

void initialize_array(int *array, size_t size);
void bubble_sort(int *array, size_t size);
void quick_sort(int *array, int low, int high);
int partition(int *array, int low, int high);
void copy_array(int *source, int *destination, size_t size);

int main() {
    int array1[ARRAY_SIZE];
    int array2[ARRAY_SIZE];
    
    // Seed the random number generator
    srand(time(NULL));
    
    // Initialize the arrays with random integers
    initialize_array(array1, ARRAY_SIZE);
    copy_array(array1, array2, ARRAY_SIZE);
    
    // Benchmark Bubble Sort
    clock_t start = clock();
    bubble_sort(array1, ARRAY_SIZE);
    clock_t end = clock();
    double bubble_time = (double)(end - start) / CLOCKS_PER_SEC;

    // Benchmark Quick Sort
    start = clock();
    quick_sort(array2, 0, ARRAY_SIZE - 1);
    end = clock();
    double quick_time = (double)(end - start) / CLOCKS_PER_SEC;

    // Print the results
    printf("Time taken for Bubble Sort: %f seconds\n", bubble_time);
    printf("Time taken for Quick Sort: %f seconds\n", quick_time);

    return 0;
}

void initialize_array(int *array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        array[i] = rand() % 10000; // Random numbers between 0 and 9999
    }
}

void bubble_sort(int *array, size_t size) {
    for (size_t i = 0; i < size - 1; i++) {
        for (size_t j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                // Swap the elements
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void quick_sort(int *array, int low, int high) {
    if (low < high) {
        // Partition the array
        int pi = partition(array, low, high);
        
        // Recursively sort the subarrays
        quick_sort(array, low, pi - 1);
        quick_sort(array, pi + 1, high);
    }
}

int partition(int *array, int low, int high) {
    int pivot = array[high]; // Pivot
    int i = (low - 1); // Index of smaller element

    for (int j = low; j <= high - 1; j++) {
        if (array[j] < pivot) {
            i++; // Increment index of smaller element
            // Swap
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
        }
    }

    // Swap the pivot element with the element at i+1
    int temp = array[i + 1];
    array[i + 1] = array[high];
    array[high] = temp;

    return i + 1;
}

void copy_array(int *source, int *destination, size_t size) {
    for (size_t i = 0; i < size; i++) {
        destination[i] = source[i];
    }
}