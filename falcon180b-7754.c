//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: curious
#include<stdio.h>
#include<stdlib.h>

#define MAX 100

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void bucketSort(int arr[], int n) {
    int i, j, max, min, range, bucket[MAX];

    // Find the maximum and minimum element in the array
    max = arr[0];
    min = arr[0];

    for (i = 1; i < n; i++) {
        if (arr[i] > max)
            max = arr[i];
        else if (arr[i] < min)
            min = arr[i];
    }

    // Calculate the range of the elements in the array
    range = max - min + 1;

    // Initialize the bucket array
    for (i = 0; i < MAX; i++)
        bucket[i] = 0;

    // Put the elements in the appropriate bucket
    for (i = 0; i < n; i++) {
        bucket[arr[i] - min]++;
    }

    // Sort the array by concatenating the elements in the appropriate order
    i = 0;
    for (j = 0; j < MAX; j++) {
        while (bucket[j] > 0) {
            arr[i++] = j + min;
            bucket[j]--;
        }
    }
}

void printArray(int arr[], int n) {
    int i;

    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[] = { 9, 3, 8, 1, 7, 4, 6, 5, 2, 0 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array:\n");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}