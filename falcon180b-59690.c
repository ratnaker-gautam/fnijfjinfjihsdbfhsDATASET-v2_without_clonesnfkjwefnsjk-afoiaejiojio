//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void bucketSort(int arr[], int n) {
    int i, j, max, min;
    int *bucket[MAX_SIZE];

    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = (int *)malloc(n * sizeof(int));
    }

    for (i = 0; i < n; i++) {
        arr[i] *= 1000; // Add randomness to values
        max = arr[i] / 10;
        min = arr[i] % 10;
        bucket[min][--max] = arr[i];
    }

    for (i = 0; i < n; i++) {
        arr[i] = bucket[arr[i] % 10][0];
    }
}

void printArray(int arr[], int n) {
    int i;

    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
}

int main() {
    int i, n;

    srand(time(NULL));
    n = rand() % 50 + 1; // Generate random number of elements

    int arr[n];

    for (i = 0; i < n; i++) {
        arr[i] = rand() % 1000; // Generate random values
    }

    printf("Before sorting:\n");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("\nAfter sorting:\n");
    printArray(arr, n);

    return 0;
}