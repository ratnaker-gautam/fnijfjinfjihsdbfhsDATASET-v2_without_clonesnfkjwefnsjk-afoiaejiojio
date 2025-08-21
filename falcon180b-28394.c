//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void bucketSort(int arr[], int n) {
    int i, j, max = arr[0], min = arr[0];
    int bucket[MAX];
    int count[MAX] = {0};

    for(i = 0; i < n; i++) {
        if(arr[i] > max)
            max = arr[i];
        if(arr[i] < min)
            min = arr[i];
    }

    int range = max - min + 1;
    int bucketSize = range / n;

    for(i = 0; i < n; i++) {
        count[arr[i] - min]++;
    }

    for(i = 0; i < n; i++) {
        for(j = 0; j < count[i]; j++) {
            bucket[j * bucketSize + i * bucketSize] = i + min;
        }
    }

    for(i = 0; i < n; i++) {
        for(j = 0; j < count[i]; j++) {
            arr[j * bucketSize + i * bucketSize] = bucket[j * bucketSize + i * bucketSize];
        }
    }
}

void printArray(int arr[], int size) {
    int i;
    for(i=0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[] = { 10, 7, 8, 9, 1, 5 };
    int n = sizeof(arr)/sizeof(arr[0]);

    printf("Unsorted array: ");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted array: ");
    printArray(arr, n);

    return 0;
}