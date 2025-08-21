//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 100

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bucketSort(int arr[], int size) {
    int bucket[MAX_SIZE];
    int max = arr[0], min = arr[0];

    // Find the minimum and maximum values in the array
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    // Calculate the range
    int range = max - min + 1;

    // Create an empty bucket array
    for (int i = 0; i < MAX_SIZE; i++) {
        bucket[i] = 0;
    }

    // Place each element in its respective bucket
    for (int i = 0; i < size; i++) {
        int index = (arr[i] - min) * MAX_SIZE / range;
        bucket[index]++;
    }

    // Sort the array by placing each element in its correct position
    int j = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        while (bucket[i] > 0) {
            arr[j++] = min + i * (max - min) / MAX_SIZE;
            bucket[i]--;
        }
    }
}

int main() {
    int arr[] = { 23, 7, 45, 1, 9, 16, 5, 12 };
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Original Array:\n");
    printArray(arr, size);

    bucketSort(arr, size);

    printf("Sorted Array:\n");
    printArray(arr, size);

    return 0;
}