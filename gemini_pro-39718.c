//GEMINI-pro DATASET v1.0 Category: Educational ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Function to generate a random number between min and max
int generate_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to swap two elements in an array
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort an array using the bubble sort algorithm
void bubble_sort(int *array, int size) {
    int i, j;
    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                swap(&array[j], &array[j + 1]);
            }
        }
    }
}

// Function to print an array
void print_array(int *array, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of random numbers
    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = generate_random_number(1, 100);
    }

    // Print the unsorted array
    printf("Unsorted array: ");
    print_array(array, ARRAY_SIZE);

    // Sort the array using the bubble sort algorithm
    bubble_sort(array, ARRAY_SIZE);

    // Print the sorted array
    printf("Sorted array: ");
    print_array(array, ARRAY_SIZE);

    return 0;
}