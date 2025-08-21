//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 1000000

void generate_random_data(int *array, int size) {
    for (int i = 0; i < size; ++i) {
        array[i] = rand() % 10000; // Random numbers between 0 and 9999
    }
}

void quicksort(int *array, int low, int high) {
    if (low < high) {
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
        int partition_index = i + 1;

        quicksort(array, low, partition_index - 1);
        quicksort(array, partition_index + 1, high);
    }
}

int binary_search(int *array, int size, int target) {
    int left = 0, right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (array[mid] == target) {
            return mid; // Target found
        }
        if (array[mid] < target) {
            left = mid + 1; // Move right
        } else {
            right = mid - 1; // Move left
        }
    }
    return -1; // Target not found
}

void print_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        if (i > 0) printf(", ");
        printf("%d", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    int array[MAX_SIZE];
    int size = MAX_SIZE;
    
    generate_random_data(array, size);
    
    printf("Generated Random Data:\n");
    print_array(array, 10); // Print first 10 numbers for brevity

    clock_t start_time = clock();
    quicksort(array, 0, size - 1);
    clock_t end_time = clock();

    printf("Sorted Data:\n");
    print_array(array, 10); // Print first 10 sorted numbers

    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    printf("Time taken to sort: %f seconds\n", time_taken);

    // Searching for a target value
    int target = 5000;
    int search_index = binary_search(array, size, target);
    
    if (search_index != -1) {
        printf("Target %d found at index %d\n", target, search_index);
    } else {
        printf("Target %d not found\n", target);
    }

    return 0;
}