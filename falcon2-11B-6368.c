//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to allocate memory for an array
int *alloc_mem(int size) {
    int *ptr;
    ptr = (int *)malloc(size * sizeof(int));
    if (ptr == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    return ptr;
}

// Function to sort an array using bubble sort
void sort_array(int *arr, int size) {
    int i, j;
    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function to print an array
void print_array(int *arr, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int size = 100;
    int *arr = alloc_mem(size);

    // Generate random integers and store in the array
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array
    sort_array(arr, size);

    // Print the sorted array
    print_array(arr, size);

    // Free the memory
    free(arr);

    return 0;
}