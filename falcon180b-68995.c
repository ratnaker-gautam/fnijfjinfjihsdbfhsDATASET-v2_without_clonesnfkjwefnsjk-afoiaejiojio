//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define MAX_VALUE 100

int main(void) {
    int arr[MAX_SIZE];
    int size = rand() % MAX_SIZE + 1;
    int sum = 0;

    // Fill array with random values
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_VALUE;
        sum += arr[i];
    }

    // Sort array using bitonic sort
    bitonicSort(arr, size);

    // Print sorted array
    printf("Sorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Calculate sum of even numbers in array
    int evenSum = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] % 2 == 0) {
            evenSum += arr[i];
        }
    }
    printf("Sum of even numbers: %d\n", evenSum);

    return 0;
}

// Bitonic sort function
void bitonicSort(int arr[], int size) {
    int gap;
    for (gap = size / 2; gap > 0; gap /= 2) {
        for (int i = 0; i < size - gap; i++) {
            if (arr[i] > arr[i + gap]) {
                int temp = arr[i];
                arr[i] = arr[i + gap];
                arr[i + gap] = temp;
            }
        }
    }

    for (gap = 1; gap < size; gap *= 2) {
        for (int i = 0; i < size - gap; i++) {
            if (arr[i] > arr[i + gap]) {
                int temp = arr[i];
                arr[i] = arr[i + gap];
                arr[i + gap] = temp;
            }
        }
    }
}