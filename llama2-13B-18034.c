//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARRAY_SIZE 100

// Structure to hold the data to be sorted
typedef struct {
    int data[MAX_ARRAY_SIZE];
    size_t length;
} array_t;

// Function to swap two elements in the array
void swap(array_t *a, int i, int j) {
    int temp = a->data[i];
    a->data[i] = a->data[j];
    a->data[j] = temp;
}

// Function to sort the array using selection sort
void sort(array_t *a) {
    size_t i, j, min_idx;

    // Loop through the array n-1 times
    for (i = 0; i < a->length - 1; i++) {
        // Find the smallest element in the unsorted portion of the array
        min_idx = i;
        for (j = i + 1; j < a->length; j++) {
            if (a->data[j] < a->data[min_idx]) {
                min_idx = j;
            }
        }

        // Swap the smallest element with the first element of the unsorted portion
        swap(a, min_idx, i);
    }
}

int main() {
    array_t data = {
        .length = 10,
        .data = {
            3, 1, 2, 6, 4, 8, 5, 9, 7
        }
    };

    sort(&data);

    printf("Sorted array: \n");
    for (size_t i = 0; i < data.length; i++) {
        printf("%d ", data.data[i]);
    }
    printf("\n");

    return 0;
}