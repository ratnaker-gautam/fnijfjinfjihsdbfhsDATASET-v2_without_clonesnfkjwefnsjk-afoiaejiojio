//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ARRAY_SIZE 100

// Function to sort an array of integers using bubble sort
void sortArray(int arr[], int low, int high) {
    int i, j, temp;

    for (i = low; i < high; i++) {
        for (j = low; j < high; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    int arr[MAX_ARRAY_SIZE];
    int i, n;

    // Generate a random array of integers
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Display the unsorted array
    printf("Unsorted array: \n");
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using bubble sort
    sortArray(arr, 0, MAX_ARRAY_SIZE - 1);

    // Display the sorted array
    printf("Sorted array: \n");
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}