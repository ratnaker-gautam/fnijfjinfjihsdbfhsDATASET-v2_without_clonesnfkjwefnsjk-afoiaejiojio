//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void bucketSort(int arr[], int n) {
    int i, j;
    int *bucket[MAX]; //initialize bucket array

    for (i = 0; i < MAX; i++) {
        bucket[i] = (int *)malloc(n * sizeof(int)); //initialize bucket array with malloc
    }

    //distribute elements into buckets
    for (i = 0; i < n; i++) {
        j = arr[i] * MAX / n;
        bucket[j] = realloc(bucket[j], (j + 1) * sizeof(int));
        bucket[j][j] = arr[i];
    }

    //sort each bucket using insertion sort
    for (i = 0; i < MAX; i++) {
        insertionSort(bucket[i], j);
    }

    //concatenate all the sorted buckets
    int k = 0;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < j; j++) {
            arr[k++] = bucket[i][j];
        }
    }
}

void insertionSort(int arr[], int n) {
    int i, j, key;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    int n, i;
    printf("Enter the number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter the elements:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    bucketSort(arr, n);

    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}