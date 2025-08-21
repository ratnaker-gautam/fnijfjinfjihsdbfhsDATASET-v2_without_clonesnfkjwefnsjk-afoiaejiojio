//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000
#define ITERATIONS 10

void bubble_sort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap arr[j] and arr[j + 1]
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = (low - 1);

        for (int j = low; j < high; j++) {
            if (arr[j] < pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }

        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        
        int pi = i + 1;

        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

void generate_random_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 10000; // Random numbers between 0 and 9999
    }
}

void benchmark_sort(void (*sort_function)(int[], int), int arr[], int size, const char *sort_name) {
    clock_t start_time = clock();
    sort_function(arr, size);
    clock_t end_time = clock();
    
    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    printf("Sorting method: %s took %f seconds\n", sort_name, time_taken);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    int arr[ARRAY_SIZE];
    generate_random_array(arr, ARRAY_SIZE);
    
    // Benchmark Bubble Sort
    printf("Starting Bubble Sort Benchmark...\n");
    int bubble_array[ARRAY_SIZE];
    for (int i = 0; i < ITERATIONS; i++) {
        generate_random_array(bubble_array, ARRAY_SIZE);
        benchmark_sort(bubble_sort, bubble_array, ARRAY_SIZE, "Bubble Sort");
    }

    // Benchmark Quick Sort
    printf("Starting Quick Sort Benchmark...\n");
    int quick_array[ARRAY_SIZE];
    for (int i = 0; i < ITERATIONS; i++) {
        generate_random_array(quick_array, ARRAY_SIZE);
        benchmark_sort(quick_sort, quick_array, ARRAY_SIZE, "Quick Sort");
    }

    printf("Benchmarking complete.\n");
    return 0;
}