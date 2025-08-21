//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

#define ARRAY_SIZE 100

void sortArray(int arr[ARRAY_SIZE]) {
    int i, j, temp;
    struct timeval start, end;
    double time_taken;

    // Initialize the array with random numbers
    for (i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Start timing the sorting process
    gettimeofday(&start, NULL);

    // Bubble sort the array
    for (i = 0; i < ARRAY_SIZE - 1; i++) {
        for (j = 0; j < ARRAY_SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // End timing the sorting process
    gettimeofday(&end, NULL);
    time_taken = difftime(end.tv_sec, start.tv_sec);

    // Print the sorted array and the time taken for sorting
    printf("Sorted array: \n");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nTime taken for sorting: %fs\n", time_taken);
}

int main() {
    int arr[ARRAY_SIZE];

    // Initialize the array with random numbers
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array
    sortArray(arr);

    return 0;
}