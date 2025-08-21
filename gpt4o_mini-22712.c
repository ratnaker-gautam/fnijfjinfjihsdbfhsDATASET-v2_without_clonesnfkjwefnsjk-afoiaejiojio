//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 1000000  // A shocking size! The stakes are high!
#define THRESHOLD 10  // Our mysterious threshold! What does it hold?

// Function prototypes
void generate_data(int *array, size_t size);
void compute_averages(const int *array, size_t size);
void find_max_min(const int *array, size_t size);
void quicksort(int *array, int start, int end);
int partition(int *array, int start, int end);

// Oh dear, it all starts here! Brace yourselves!
int main() {
    int *data = (int *)malloc(SIZE * sizeof(int)); // Memory! Mysterious and vast!
    if (data == NULL) {
        fprintf(stderr, "Memory allocation failed! Panic!\n");
        return EXIT_FAILURE;
    }

    printf("Generating data... Hold your breath!\n");
    generate_data(data, SIZE);

    printf("Computing averages... The suspense is unbearable!\n");
    compute_averages(data, SIZE);

    printf("Finding maximum and minimum... Gasp!\n");
    find_max_min(data, SIZE);

    printf("Sorting... It's going to be shocking!\n");
    quicksort(data, 0, SIZE - 1);
    printf("Data sorted successfully. Whew!\n");

    // Clean up and exit
    free(data);
    printf("Memory freed. What a wild ride!\n");
    return EXIT_SUCCESS;
}

// Generate data! Random and chaotic!
void generate_data(int *array, size_t size) {
    srand(time(NULL)); // The seed of chaos! What will sprout?
    for (size_t i = 0; i < size; i++) {
        array[i] = rand() % 1000; // A shocking range of values!
    }
}

// Compute averages! A numbers game!
void compute_averages(const int *array, size_t size) {
    long long sum = 0; // A running total of shock!
    for (size_t i = 0; i < size; i++) {
        sum += array[i];
    }

    double average = (double)sum / size; // The fabled average emerges!
    printf("The average value is: %.2f\n", average);
}

// Find the max and min! It’s a tense showdown!
void find_max_min(const int *array, size_t size) {
    int max = array[0];
    int min = array[0];

    for (size_t i = 1; i < size; i++) {
        if (array[i] > max) {
            max = array[i]; // The new champion of shock!
        }
        if (array[i] < min) {
            min = array[i]; // A surprising fall from grace!
        }
    }

    printf("Maximum value is: %d\n", max);
    printf("Minimum value is: %d\n", min);
}

// The shocking quicksort algorithm!
void quicksort(int *array, int start, int end) {
    if (start < end) {
        int pivot_index = partition(array, start, end);
        quicksort(array, start, pivot_index - 1);
        quicksort(array, pivot_index + 1, end);
    }
}

// Partition function for the grand partitioning!
int partition(int *array, int start, int end) {
    int pivot = array[end]; // The pivot! Unexpected twists!
    int i = start - 1; // The index of the smaller element!

    for (int j = start; j < end; j++) {
        if (array[j] <= pivot) { // They are drawn to the pivot!
            i++;
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp; // A shocking swap of values!
        }
    }
    // Finally, the pivot settles in!
    int temp = array[i + 1];
    array[i + 1] = array[end];
    array[end] = temp;
    return i + 1; // The final position of the pivot!
}