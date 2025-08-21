//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define SORT_MAX 100

// Define a comparison function to sort the array
int compare(const void *a, const void *b) {
    int *aa = (int *)a;
    int *bb = (int *)b;
    if (*aa > *bb) {
        return 1;
    } else if (*aa < *bb) {
        return -1;
    } else {
        return 0;
    }
}

// Define the main function
int main() {
    int arr[SORT_MAX] = {42, 13, 21, 7, 3, 11, 17, 25, 19};
    int i, j, swapped;

    // Print the initial array
    printf("Initial array: ");
    for (i = 0; i < SORT_MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using selection sort
    for (i = 0; i < SORT_MAX - 1; i++) {
        // Find the smallest element in the unsorted portion of the array
        swapped = 0;
        for (j = i + 1; j < SORT_MAX; j++) {
            if (compare(arr + i, arr + j) > 0) {
                // Swap the smallest element with the first element of the unsorted portion
                swap(arr[i], arr[j]);
                swapped = 1;
            }
        }
        // If no swaps were made, the array is sorted
        if (!swapped) {
            break;
        }
    }

    // Print the sorted array
    printf("Sorted array: ");
    for (i = 0; i < SORT_MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

// Define a function to swap two integers
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}