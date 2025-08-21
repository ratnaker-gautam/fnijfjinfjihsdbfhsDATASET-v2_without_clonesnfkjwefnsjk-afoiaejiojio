//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000 // The size of our happy little array

// Function to initialize array with random numbers
void initialize_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100; // Filling with numbers from 0 to 99
    }
}

// Happy function to compute sum using a simple loop
int sum_with_loop(int *array, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum;
}

// Happy function to compute sum using pointer arithmetic
int sum_with_pointer(int *array, int size) {
    int sum = 0;
    int *end = array + size; // Get the end of the array

    for (int *ptr = array; ptr < end; ptr++) {
        sum += *ptr; // Dereference the pointer to get value
    }
    return sum;
}

// A joyous function to benchmark the execution time of a given function
void benchmark(const char *label, int (*func)(int*, int), int *array, int size) {
    clock_t start = clock(); // Start the clock!
    
    // Whimsical calculation
    int result = func(array, size);
    
    clock_t end = clock(); // Stop the clock!
    
    double time_spent = ((double)(end - start)) / CLOCKS_PER_SEC; // Calculate time in seconds
    
    // Let's cheerfully print the result
    printf("The result of %s is: %d\n", label, result);
    printf("Time taken by %s: %.5f seconds\n\n", label, time_spent);
}

int main() {
    // Seed the random number generator for some festive randomness
    srand(time(NULL));
    
    // Our big, happy array!
    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        printf("Memory allocation failed! :(\n");
        return 1;
    }
    
    // Make our array so cheerful with numbers!
    initialize_array(array, ARRAY_SIZE);
    
    // Benchmark the first happy algorithm
    benchmark("Sum with Loop", sum_with_loop, array, ARRAY_SIZE);
    
    // Benchmark the second cheerful algorithm
    benchmark("Sum with Pointer", sum_with_pointer, array, ARRAY_SIZE);
    
    // Free our happy array!
    free(array);
    
    // Let's finish this program with a joyful message!
    printf("Benchmarking complete! Have a blessed day! 🎉\n");
    
    return 0;
}