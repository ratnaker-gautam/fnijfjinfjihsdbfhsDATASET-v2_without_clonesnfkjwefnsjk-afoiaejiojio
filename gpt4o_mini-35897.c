//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ELEMENTS 100000
#define THRESHOLD 1000

void generate_random_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000; // Random numbers between 0 and 999
    }
}

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void sort_using_quick(int *array, int size) {
    qsort(array, size, sizeof(int), compare);
}

void compute_mean_median(int *array, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    double mean = (double)sum / size;

    double median;
    if (size % 2 == 0) {
        median = (array[size / 2 - 1] + array[size / 2]) / 2.0;
    } else {
        median = array[size / 2];
    }

    printf("Mean: %.2f, Median: %.2f\n", mean, median);
}

void optimized_operations(int *array, int size) {
    if (size < THRESHOLD) {
        // For smaller arrays, use a simple bubble sort for demonstration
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
    } else {
        // Larger arrays handled by quicksort
        sort_using_quick(array, size);
    }
}

void perform_analysis() {
    srand(time(NULL));
    int *array = malloc(MAX_ELEMENTS * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    generate_random_array(array, MAX_ELEMENTS);

    printf("Analyzing %d elements...\n", MAX_ELEMENTS);
    optimized_operations(array, MAX_ELEMENTS);
    
    compute_mean_median(array, MAX_ELEMENTS);

    free(array);
}

int main() {
    printf("Welcome to the Performance-Critical Analysis Tool!\n");
    printf("Hold on tight; we’re generating an array of random integers!\n");
    perform_analysis();
    printf("All operations completed successfully! Time to reveal the magic...\n");
    return 0;
}