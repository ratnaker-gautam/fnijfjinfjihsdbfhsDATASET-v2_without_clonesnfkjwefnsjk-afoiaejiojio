//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>

// Define the maximum number of elements in the array.
#define MAX_ARRAY_SIZE 100

// Define the maximum number of iterations in the loop.
#define MAX_ITERATIONS 1000

// Define the maximum value for the random numbers.
#define MAX_RANDOM_VALUE 100

// Generate a random number between 0 and MAX_RANDOM_VALUE.
int generate_random_number() {
    return rand() % (MAX_RANDOM_VALUE + 1);
}

// Initialize the array with random numbers.
void initialize_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = generate_random_number();
    }
}

// Print the array to the console.
void print_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

// Find the maximum element in the array.
int find_max_element(int *array, int size) {
    int max_element = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] > max_element) {
            max_element = array[i];
        }
    }
    return max_element;
}

// Find the minimum element in the array.
int find_min_element(int *array, int size) {
    int min_element = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] < min_element) {
            min_element = array[i];
        }
    }
    return min_element;
}

// Calculate the average of the elements in the array.
double calculate_average(int *array, int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum / size;
}

// Sort the array in ascending order.
void sort_array(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (array[i] > array[j]) {
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }
}

// Reverse the array.
void reverse_array(int *array, int size) {
    for (int i = 0; i < size / 2; i++) {
        int temp = array[i];
        array[i] = array[size - i - 1];
        array[size - i - 1] = temp;
    }
}

// Main function.
int main() {
    // Declare the array.
    int array[MAX_ARRAY_SIZE];

    // Initialize the array with random numbers.
    initialize_array(array, MAX_ARRAY_SIZE);

    // Print the original array.
    printf("Original array: ");
    print_array(array, MAX_ARRAY_SIZE);

    // Find the maximum element in the array.
    int max_element = find_max_element(array, MAX_ARRAY_SIZE);

    // Find the minimum element in the array.
    int min_element = find_min_element(array, MAX_ARRAY_SIZE);

    // Calculate the average of the elements in the array.
    double average = calculate_average(array, MAX_ARRAY_SIZE);

    // Sort the array in ascending order.
    sort_array(array, MAX_ARRAY_SIZE);

    // Reverse the array.
    reverse_array(array, MAX_ARRAY_SIZE);

    // Print the modified array.
    printf("Modified array: ");
    print_array(array, MAX_ARRAY_SIZE);

    // Print the maximum element in the array.
    printf("Maximum element: %d\n", max_element);

    // Print the minimum element in the array.
    printf("Minimum element: %d\n", min_element);

    // Print the average of the elements in the array.
    printf("Average: %.2f\n", average);

    return 0;
}