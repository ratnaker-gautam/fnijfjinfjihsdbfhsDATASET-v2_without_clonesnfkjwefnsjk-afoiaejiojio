//Falcon-180B DATASET v1.0 Category: Memory management ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define SIZE 1000

int main() {
    int *arr;
    int i, n;

    // Allocate memory dynamically
    arr = (int *) malloc(SIZE * sizeof(int));

    if (arr == NULL) {
        printf("Memory could not be allocated\n");
        exit(1);
    }

    // Initialize the array
    for (i = 0; i < SIZE; i++) {
        arr[i] = 0;
    }

    // Read the number of elements to be entered
    printf("Enter the number of elements to be entered: ");
    scanf("%d", &n);

    // Dynamically allocate memory for the array
    int *new_arr = (int *) realloc(arr, n * sizeof(int));

    if (new_arr == NULL) {
        printf("Memory could not be allocated\n");
        exit(1);
    }

    // Initialize the array
    for (i = 0; i < n; i++) {
        new_arr[i] = 0;
    }

    // Read the elements from the user
    printf("Enter the elements: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &new_arr[i]);
    }

    // Sort the array using bubble sort
    for (i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (new_arr[j] > new_arr[j + 1]) {
                int temp = new_arr[j];
                new_arr[j] = new_arr[j + 1];
                new_arr[j + 1] = temp;
            }
        }
    }

    // Print the sorted array
    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", new_arr[i]);
    }

    // Free the memory allocated
    free(new_arr);

    return 0;
}