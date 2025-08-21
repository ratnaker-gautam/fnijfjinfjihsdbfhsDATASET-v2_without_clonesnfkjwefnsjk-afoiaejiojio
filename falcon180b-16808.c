//Falcon-180B DATASET v1.0 Category: Memory management ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define SIZE 100 // size of the array

int main() {
    int *arr; // pointer to the array
    int i; // loop counter

    // allocate memory for the array
    arr = (int*) malloc(SIZE * sizeof(int));

    // check if memory allocation was successful
    if (arr == NULL) {
        printf("Error: Memory allocation failed!\n");
        exit(1);
    }

    // initialize the array with random values
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // print the array
    printf("Original array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // sort the array in descending order
    for (i = 0; i < SIZE - 1; i++) {
        for (int j = i + 1; j < SIZE; j++) {
            if (arr[i] < arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    // print the sorted array
    printf("Sorted array in descending order:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // free the memory allocated for the array
    free(arr);

    return 0;
}