//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Function to swap two elements in an array
void swap(int arr[], int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Function to sort the array using selection sort
void select_sort(int arr[], int n) {
    int i, j, min_idx;

    // Iterate through the array n-1 times
    for (i = 0; i < n - 1; i++) {
        // Find the smallest element in the unsorted portion of the array
        min_idx = i;
        for (j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }

        // Swap the smallest element with the first element of the unsorted portion
        swap(arr, min_idx, i);
    }
}

int main() {
    // Generate a random array of integers
    int arr[ARRAY_SIZE] = {23, 42, 11, 67, 88, 27, 17, 39, 54};

    // Print the unsorted array
    printf("Unsorted array: \n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using selection sort
    select_sort(arr, ARRAY_SIZE);

    // Print the sorted array
    printf("Sorted array: \n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Get the current time
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    long int start_time = ts.tv_sec;

    // Sort the array 100 times
    for (int i = 0; i < 100; i++) {
        select_sort(arr, ARRAY_SIZE);
    }

    // Get the current time
    clock_gettime(CLOCK_MONOTONIC, &ts);
    long int end_time = ts.tv_sec;

    // Calculate the time taken for sorting
    long int time_taken = end_time - start_time;

    // Print the time taken for sorting
    printf("Time taken for sorting: %ld seconds\n", time_taken);

    return 0;
}