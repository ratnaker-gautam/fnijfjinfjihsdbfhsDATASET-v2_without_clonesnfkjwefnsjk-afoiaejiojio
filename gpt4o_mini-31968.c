//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ARRAY_SIZE 1000000
#define MAX_OPS 50 // Maximum times operation will be repeated

// Function prototypes
void initialize_array(int *array, int size);
void bubble_sort(int *array, int size);
void quick_sort(int *array, int low, int high);
int partition(int *array, int low, int high);
double measure_time(void (*func)(int *, int), int *array, int size);
double measure_quick_sort_time(int *array, int size);
void print_array(int *array, int size);

int main() {
    srand(time(NULL)); // Initialize random seed

    // Allocate memory for the test array
    int *array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    initialize_array(array, ARRAY_SIZE);

    printf("Benchmarking Sorting Algorithms...\n");

    // Measure Bubble Sort Time
    double bubble_sort_time = measure_time(bubble_sort, array, ARRAY_SIZE);
    printf("Bubble Sort Time: %f seconds\n", bubble_sort_time);

    // Initialize array again for the next sort
    initialize_array(array, ARRAY_SIZE);

    // Measure Quick Sort Time
    double quick_sort_time = measure_quick_sort_time(array, ARRAY_SIZE);
    printf("Quick Sort Time: %f seconds\n", quick_sort_time);

    // Clean up
    free(array);

    return 0;
}

// Initialize the array with random values
void initialize_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % (size * 10); // Random numbers between 0 and size*10
    }
}

// Implementation of Bubble Sort
void bubble_sort(int *array, int size) {
    int temp;
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                // Swap values
                temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

// Implementation of Quick Sort
void quick_sort(int *array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);

        quick_sort(array, low, pi - 1);
        quick_sort(array, pi + 1, high);
    }
}

// Partition function for Quick Sort
int partition(int *array, int low, int high) {
    int pivot = array[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (array[j] < pivot) {
            i++;
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
        }
    }
    int temp = array[i + 1];
    array[i + 1] = array[high];
    array[high] = temp;
    return (i + 1);
}

// Measure execution time for a sorting function
double measure_time(void (*func)(int *, int), int *array, int size) {
    clock_t start, end;
    start = clock();
    func(array, size);
    end = clock();

    return ((double) (end - start)) / CLOCKS_PER_SEC;
}

// Measure execution time for Quick Sort specifically
double measure_quick_sort_time(int *array, int size) {
    clock_t start, end;
    start = clock();
    quick_sort(array, 0, size - 1);
    end = clock();

    return ((double) (end - start)) / CLOCKS_PER_SEC;
}

// Print the array (for debug purposes)
void print_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}