//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITERATIONS 10000

// Function to generate random numbers simulating a post-apocalyptic resource hunt
void resource_hunt(int *resources, int size) {
    for (int i = 0; i < size; i++) {
        resources[i] = rand() % 100; // Simulate finding resources between 0 and 99
    }
}

// Function to compare two sorting algorithms: Bubble sort and Quick sort
void bubble_sort(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int partition(int *arr, int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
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
    return (i + 1);
}

void quick_sort(int *arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

// Main function that benchmarks the two sorting algorithms
int main() {
    srand(time(0)); // Seed for random number generation

    int resources[MAX_ITERATIONS];
    resource_hunt(resources, MAX_ITERATIONS);

    // Create a copy of resources for bubble sort
    int resources_copy[MAX_ITERATIONS];
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        resources_copy[i] = resources[i];
    }

    // Benchmark Bubble Sort
    clock_t start_time = clock();
    bubble_sort(resources_copy, MAX_ITERATIONS);
    clock_t end_time = clock();
    double bubble_sort_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    // Display results of Bubble Sort
    printf("In a world barren of resources, it took %.6f seconds to sort the forage using Bubble Sort.\n", bubble_sort_time);

    // Prepare for Quick Sort
    // Reset resources_copy back to original resources
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        resources_copy[i] = resources[i];
    }

    // Benchmark Quick Sort
    start_time = clock();
    quick_sort(resources_copy, 0, MAX_ITERATIONS - 1);
    end_time = clock();
    double quick_sort_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    // Display results of Quick Sort
    printf("In a world where speed matters, it took %.6f seconds to sort the forage using Quick Sort.\n", quick_sort_time);

    // Summarize findings
    if (bubble_sort_time < quick_sort_time) {
        printf("Remarkable! In this post-apocalyptic realm, Bubble Sort pranced through the chaos faster!\n");
    } else {
        printf("Victory for Quick Sort! It maneuvered through the rubble with speed and efficiency!\n");
    }

    return 0;
}