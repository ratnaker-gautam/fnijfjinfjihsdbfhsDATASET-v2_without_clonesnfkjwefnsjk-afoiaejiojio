//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of elements in the array
#define MAX_SIZE 100

// Define the structure of an element in the array
typedef struct {
    int value;
    char name[20];
} element;

// Define the comparison function for qsort
int compare(const void *a, const void *b) {
    element *e1 = (element *)a;
    element *e2 = (element *)b;

    // Sort by value in ascending order
    return e1->value - e2->value;
}

// Define the main function
int main() {
    // Create an array of elements
    element arr[MAX_SIZE];

    // Initialize the array with random values
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i].value = rand() % 100;
        sprintf(arr[i].name, "Element %d", i);
    }

    // Print the unsorted array
    printf("Unsorted array:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d %s\n", arr[i].value, arr[i].name);
    }

    // Sort the array using qsort
    qsort(arr, MAX_SIZE, sizeof(element), compare);

    // Print the sorted array
    printf("\nSorted array:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d %s\n", arr[i].value, arr[i].name);
    }

    return 0;
}