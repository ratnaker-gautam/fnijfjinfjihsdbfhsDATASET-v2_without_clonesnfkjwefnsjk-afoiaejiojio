//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define ARRAY_SIZE 100000
#define MAX_VALUE 1000

// Function to generate random numbers
void generate_random_array(int *array, size_t size) {
    for(size_t i = 0; i < size; i++) {
        array[i] = rand() % MAX_VALUE;
    }
}

// Function to find the maximum value in an array
int find_maximum(int *array, size_t size) {
    int max_val = array[0];
    for(size_t i = 1; i < size; i++) {
        if(array[i] > max_val) {
            max_val = array[i];
        }
    }
    return max_val;
}

// Function to calculate the average of an array
double calculate_average(int *array, size_t size) {
    long sum = 0;
    for(size_t i = 0; i < size; i++) {
        sum += array[i];
    }
    return (double)sum / size;
}

// Function to sort an array using bubble sort
void bubble_sort(int *array, size_t size) {
    for(size_t i = 0; i < size - 1; i++) {
        for(size_t j = 0; j < size - i - 1; j++) {
            if(array[j] > array[j + 1]) {
                // Swap values
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

// Function to print the first few elements of an array
void print_sample_array(int *array, size_t size) {
    printf("First 10 elements of the array: ");
    for(size_t i = 0; i < (size < 10 ? size : 10); i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand((unsigned)time(NULL)); // Seed for random number generation
    
    int *array = malloc(ARRAY_SIZE * sizeof(int)); // Dynamically allocate memory for the array
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    generate_random_array(array, ARRAY_SIZE); // Generate random numbers
    printf("Random array generated!\n");

    print_sample_array(array, ARRAY_SIZE); // Print a sample of the array

    int max_value = find_maximum(array, ARRAY_SIZE);
    printf("Maximum value in the array: %d\n", max_value);
    
    double average_value = calculate_average(array, ARRAY_SIZE);
    printf("Average value of the array: %.2f\n", average_value);

    printf("Sorting the array...\n");
    bubble_sort(array, ARRAY_SIZE);
    printf("Array sorted successfully!\n");

    print_sample_array(array, ARRAY_SIZE); // Print the same portion of the sorted array

    free(array); // Release allocated memory
    printf("Memory has been freed. Have a wonderful day!\n");
    return EXIT_SUCCESS;
}