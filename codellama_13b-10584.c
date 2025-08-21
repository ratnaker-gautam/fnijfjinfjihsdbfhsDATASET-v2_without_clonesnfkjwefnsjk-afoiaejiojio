//Code Llama-13B DATASET v1.0 Category: Sorting ; Style: configurable
/*
 * A configurable sorting example program in C.
 */

#include <stdio.h>
#include <stdlib.h>

// Define a sorting function
void sort(int *arr, int size, int (*compare)(int, int)) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (compare(arr[i], arr[j]) > 0) {
                int tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
            }
        }
    }
}

// Define a comparison function
int compare_asc(int a, int b) {
    return a - b;
}

// Define a comparison function
int compare_desc(int a, int b) {
    return b - a;
}

int main() {
    // Initialize an array
    int arr[] = {10, 8, 3, 4, 6, 2, 1, 5, 7, 9};
    int size = sizeof(arr) / sizeof(arr[0]);

    // Sort the array in ascending order
    sort(arr, size, compare_asc);
    printf("Ascending order: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array in descending order
    sort(arr, size, compare_desc);
    printf("Descending order: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}