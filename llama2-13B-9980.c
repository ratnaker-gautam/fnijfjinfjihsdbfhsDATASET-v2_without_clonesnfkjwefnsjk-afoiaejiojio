//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Function to swap two elements in an array
void swap(int arr[], int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Function to sort the array using insertion sort
void insertion_sort(int arr[], int left, int right) {
    int i, j;

    for (i = left + 1; i <= right; i++) {
        int current = arr[i];
        int j = left - 1;

        // Find the right position for the current element
        while (j >= 0 && arr[j] > current) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = current;
    }
}

int main() {
    int arr[ARRAY_SIZE] = {0};
    int i, j, k;
    int random_num;

    // Generate random numbers and fill the array
    for (i = 0; i < ARRAY_SIZE; i++) {
        random_num = rand() % 100;
        arr[i] = random_num;
    }

    // Display the unsorted array
    printf("Unsorted array: \n");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using insertion sort
    insertion_sort(arr, 0, ARRAY_SIZE - 1);

    // Display the sorted array
    printf("Sorted array: \n");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}