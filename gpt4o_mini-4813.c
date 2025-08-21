//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define ARRAY_SIZE 1000000

// Function prototypes
void initialize_array(int* array, int size);
void bubble_sort(int* array, int size);
void quick_sort(int* array, int left, int right);
int partition(int* array, int left, int right);
void print_array(int* array, int size);
double calculate_average_time(void (*sort_function)(int*, int), int* array, int size);

int main() {
    printf("Welcome to the Grateful Performance-Critical Component Example!\n");

    // Allocate memory for the array
    int* array = (int*)malloc(ARRAY_SIZE * sizeof(int));
    if (!array) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }
    
    // Initialize the random number generator
    srand(time(NULL));
    initialize_array(array, ARRAY_SIZE);
    
    // Print a sample of the unsorted array
    printf("Sample of unsorted array:\n");
    print_array(array, 10);
    
    // Measure the performance of bubble sort
    printf("\nStarting Bubble Sort...\n");
    double bubble_sort_time = calculate_average_time(bubble_sort, array, ARRAY_SIZE);
    printf("Bubble Sort completed in: %.6f seconds\n", bubble_sort_time);
    
    // Reinitialize the array
    initialize_array(array, ARRAY_SIZE);
    
    // Measure the performance of quick sort
    printf("\nStarting Quick Sort...\n");
    double quick_sort_time = calculate_average_time(quick_sort, array, ARRAY_SIZE);
    printf("Quick Sort completed in: %.6f seconds\n", quick_sort_time);
  
    // Print a sample of the sorted array
    printf("\nSample of sorted array:\n");
    print_array(array, 10);

    // Clean up and free the allocated memory
    free(array);
    printf("\nThank you for using the Grateful Performance-Critical Component Example!\n");
    return EXIT_SUCCESS;
}

void initialize_array(int* array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % INT_MAX; // Populate array with random integers
    }
}

void bubble_sort(int* array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                // Swap
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void quick_sort(int* array, int left, int right) {
    if (left < right) {
        int pivot_index = partition(array, left, right);
        quick_sort(array, left, pivot_index - 1);
        quick_sort(array, pivot_index + 1, right);
    }
}

int partition(int* array, int left, int right) {
    int pivot = array[right];
    int i = left - 1;

    for (int j = left; j < right; j++) {
        if (array[j] <= pivot) {
            i++;
            // Swap
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
        }
    }
    // Swap pivot
    int temp = array[i + 1];
    array[i + 1] = array[right];
    array[right] = temp;

    return i + 1;
}

void print_array(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

double calculate_average_time(void (*sort_function)(int*, int), int* array, int size) {
    clock_t start, end;
    start = clock();
    sort_function(array, size);
    end = clock();
    return ((double)(end - start)) / CLOCKS_PER_SEC;
}