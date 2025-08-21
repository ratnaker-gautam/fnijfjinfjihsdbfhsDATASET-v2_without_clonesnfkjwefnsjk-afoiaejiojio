//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

int main() {
    int arr[MAX_SIZE];
    int n, i;
    srand(time(NULL));

    // Initialize the array with random integers
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array using bitonic sort
    bitonicSort(arr, 0, MAX_SIZE - 1);

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

// Bitonic sort function
void bitonicSort(int arr[], int low, int high) {
    int i, j, k;

    // Sort the first half of the array
    for (i = low; i <= high / 2; i++) {
        for (j = i; j <= high && arr[j] < arr[i]; j++) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    // Sort the second half of the array
    for (i = high / 2; i >= low; i--) {
        for (j = high; j >= i && arr[j] > arr[i]; j--) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    // Merge the two halves
    for (i = low, j = high / 2, k = 0; i <= j; i++, j--) {
        if (arr[i] <= arr[j]) {
            arr[k++] = arr[i++];
        } else {
            arr[k++] = arr[j--];
        }
    }

    // Copy any remaining elements from the first half
    while (i <= high / 2) {
        arr[k++] = arr[i++];
    }
}