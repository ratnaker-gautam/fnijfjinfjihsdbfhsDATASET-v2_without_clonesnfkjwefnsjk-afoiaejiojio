//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 10000

// Function to perform bubble sort
void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                // Swap arr[j] and arr[j+1]
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

// Function to perform selection sort
void selection_sort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        int min_idx = i;
        for (int j = i+1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        // Swap the found minimum element with the first element
        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

// Function to perform insertion sort
void insertion_sort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        // Move elements of arr[0..i-1], that are greater than key,
        // to one position ahead of their current position
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// Function to fill an array with random integers
void fill_array_random(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000; // Random number between 0 and 9999
    }
}

// Function to copy one array to another
void copy_array(int source[], int destination[], int n) {
    for (int i = 0; i < n; i++) {
        destination[i] = source[i];
    }
}

// Function to benchmark the sorting algorithms
void benchmark_sorting(void (*sort_function)(int[], int), int arr[], int n, const char *sort_name) {
    clock_t start, end;
    double cpu_time_used;

    int *temp_array = (int *)malloc(n * sizeof(int));
    if (temp_array == NULL) {
        perror("Error allocating memory!");
        exit(EXIT_FAILURE);
    }

    copy_array(arr, temp_array, n);

    start = clock();
    sort_function(temp_array, n);
    end = clock();
    
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Sorting %s took %f seconds for %d elements.\n", sort_name, cpu_time_used, n);

    free(temp_array);
}

int main() {
    srand(time(NULL)); // Seed for random number generator

    int arr[MAX_SIZE];
    
    // Test sorting algorithms with different sizes
    for (int size = 1000; size <= MAX_SIZE; size *= 2) {
        fill_array_random(arr, size);

        benchmark_sorting(bubble_sort, arr, size, "Bubble Sort");
        fill_array_random(arr, size); // Reset array
        benchmark_sorting(selection_sort, arr, size, "Selection Sort");
        fill_array_random(arr, size); // Reset array
        benchmark_sorting(insertion_sort, arr, size, "Insertion Sort");
    }

    return 0;
}