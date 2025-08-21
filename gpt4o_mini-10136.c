//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000
#define NUM_ITERATIONS 100

// Function to perform some serious calculation (or not)
void do_some_math(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] *= (i % 2) ? 1 : 0; // Just playing around
    }
}

// A very complex function to sort the array (using bubble sort just to keep it funky)
void bubble_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                // Swapping without much grace
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

// This function will execute the wild benchmark
void run_benchmark() {
    // Create some random fruits to test our benchmark
    int *fruits = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (fruits == NULL) {
        printf("Oh no! Out of fruits! \n");
        exit(EXIT_FAILURE);
    }

    // Populating the fruits array with random sizes (or in this case, numbers)
    for (int i = 0; i < ARRAY_SIZE; i++) {
        fruits[i] = rand() % 1000; // Some random values
    }

    printf("Fruits are getting scrambled...\n");

    // Start measuring time
    clock_t start = clock();
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        do_some_math(fruits, ARRAY_SIZE); // Do some questionable math
        bubble_sort(fruits, ARRAY_SIZE); // Sort it out with our funky bubble sort
    }
    clock_t end = clock();

    // Calculate total time taken
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("It took %f seconds to sort and mathify %d fruits %d times.\n", time_taken, ARRAY_SIZE, NUM_ITERATIONS);

    // Free the fruits (we don't eat them though)
    free(fruits);
}

int main() {
    printf("Welcome to the Fruit Basket Benchmarking Extravaganza!\n");
    srand(time(NULL)); // Sweet randomness!

    run_benchmark();

    printf("Thanks for joining the Fruit Basket Benchmark, come back for seconds!\n");

    return 0;
}