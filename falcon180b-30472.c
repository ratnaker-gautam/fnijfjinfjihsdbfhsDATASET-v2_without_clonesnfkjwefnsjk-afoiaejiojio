//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define LENGTH 1000

int main() {
    int arr[LENGTH];
    int i, j;
    srand(time(NULL));

    // Populate array with random integers
    for (i = 0; i < LENGTH; i++) {
        arr[i] = rand() % 100;
    }

    // Print original array
    printf("Original array:\n");
    for (i = 0; i < LENGTH; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort array using bitonic sort
    bitonicSort(arr, LENGTH);

    // Print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < LENGTH; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

// Bitonic sort function
void bitonicSort(int arr[], int n) {
    int i, j, k, temp;

    // Sort even and odd elements separately
    for (k = 1; k <= n; k *= 2) {
        for (i = 0; i < n; i += 2 * k) {
            for (j = i; j < i + k - 1; j++) {
                if (arr[j] > arr[j + 1]) {
                    temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
            for (j = i + k - 1; j < i + 2 * k - 1; j++) {
                if (arr[j] > arr[j - k + 1]) {
                    temp = arr[j];
                    arr[j] = arr[j - k + 1];
                    arr[j - k + 1] = temp;
                }
            }
        }
    }

    // Merge even and odd elements
    for (k = 2; k <= n; k *= 2) {
        for (i = 0; i < n; i += 2 * k) {
            for (j = i; j < i + k - 1; j++) {
                if (arr[j] > arr[j + k]) {
                    temp = arr[j];
                    arr[j] = arr[j + k];
                    arr[j + k] = temp;
                }
            }
        }
    }
}