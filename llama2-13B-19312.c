//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 100

// Structure to hold a single element of the array
typedef struct {
    int value;
    int index;
} element;

// Function to swap two elements
void swap(element *a, element *b) {
    element temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort the array using bubble sort
void sort(element *array) {
    int i, j;
    for (i = 0; i < ARRAY_SIZE - 1; i++) {
        for (j = 0; j < ARRAY_SIZE - i - 1; j++) {
            if (array[j].value > array[j + 1].value) {
                swap(&array[j], &array[j + 1]);
            }
        }
    }
}

// Function to print the sorted array
void print(element *array) {
    int i;
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i].value);
    }
    printf("\n");
}

int main() {
    // Initialize the array with random values
    element array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i].value = rand() % 100;
        array[i].index = i;
    }

    // Sort the array using bubble sort
    sort(array);

    // Print the sorted array
    print(array);

    return 0;
}