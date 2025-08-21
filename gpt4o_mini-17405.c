//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000
#define NUM_TRIALS 10

void initialize_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void sort_array(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void measure_sort_time(int *array, int size) {
    clock_t start_time, end_time;
    double total_time;

    // Run the sorting process several times to average the time
    for (int trial = 0; trial < NUM_TRIALS; trial++) {
        // Reset the array values each time
        initialize_array(array, size);

        // Start measuring time
        start_time = clock();
        sort_array(array, size);
        end_time = clock();

        total_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
        printf("Trial %d: Sorting time: %f seconds\n", trial + 1, total_time);
    }
}

void print_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
        if (i > 0 && i % 50 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    
    int *array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    printf("Array sorting benchmark:\n");

    measure_sort_time(array, ARRAY_SIZE);

    // Uncomment the next line to print the sorted array (may be long!)
    // print_array(array, ARRAY_SIZE);

    free(array);

    return EXIT_SUCCESS;
}