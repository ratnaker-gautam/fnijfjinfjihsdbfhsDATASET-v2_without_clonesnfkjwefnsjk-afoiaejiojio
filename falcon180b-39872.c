//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define MAX_VALUE 100

int main() {
    int arr[SIZE];
    int i;

    // Initialize array with random values
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % MAX_VALUE;
    }

    // Print original array
    printf("Original Array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort array using bitonic sort
    bitonicSort(arr, SIZE);

    // Print sorted array
    printf("Sorted Array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

// Bitonic sort function
void bitonicSort(int arr[], int n) {
    int i, j, k, temp;
    for (i = 0; i < n; i++) {
        // Sort in ascending order
        for (j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
        // Sort in descending order
        for (j = 0; j < n-i-1; j++) {
            if (arr[j] < arr[j+1]) {
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}