//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define SORT_ARRAY_SIZE 10

void bubble_sort(int arr[SORT_ARRAY_SIZE]) {
    int i, j, temp;

    // Check if the array is already sorted
    if (is_sorted(arr)) {
        printf("Array is already sorted, doing nothing...\n");
        return;
    }

    // Set the array to be sorted
    for (i = 0; i < SORT_ARRAY_SIZE; i++) {
        arr[i] = i + 1;
    }

    // Sort the array using bubble sort
    for (i = 0; i < SORT_ARRAY_SIZE - 1; i++) {
        for (j = 0; j < SORT_ARRAY_SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // Print the sorted array
    printf("Sorted array: \n");
    for (i = 0; i < SORT_ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int is_sorted(int arr[SORT_ARRAY_SIZE]) {
    int i, j;

    for (i = 0; i < SORT_ARRAY_SIZE - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    int arr[SORT_ARRAY_SIZE];

    // Initialize the array with random numbers
    for (int i = 0; i < SORT_ARRAY_SIZE; i++) {
        arr[i] = rand() % 10 + 1;
    }

    // Sort the array
    bubble_sort(arr);

    return 0;
}