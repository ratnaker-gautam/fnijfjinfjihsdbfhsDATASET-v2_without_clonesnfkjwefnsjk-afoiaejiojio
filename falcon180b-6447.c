//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void bucketSort(int arr[], int n) {
    int i, j, max = arr[0], min = arr[0], range, bucket[MAX] = {0};

    for (i = 0; i < n; i++) {
        if (arr[i] > max)
            max = arr[i];
        if (arr[i] < min)
            min = arr[i];
    }

    range = max - min + 1;

    for (i = 0; i < n; i++) {
        arr[i] = (arr[i] - min) * range;
        bucket[arr[i] / range]++;
    }

    for (i = 0; i < MAX; i++) {
        for (j = 0; j < bucket[i]; j++) {
            arr[j * range + min] = i * range + min;
            j++;
        }
    }
}

void printArray(int arr[], int size) {
    int i;

    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);

    printf("\n");
}

int main() {
    int arr[] = {12, 11, 13, 5, 6, 7};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array:\n");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}