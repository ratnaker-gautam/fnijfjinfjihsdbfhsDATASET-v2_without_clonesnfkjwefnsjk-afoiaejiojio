//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define MAX_VALUE 1000

int main() {
    srand(time(NULL));

    int arr[MAX_SIZE];
    int n;

    printf("Enter the size of the array: ");
    scanf("%d", &n);

    printf("Enter the elements of the array:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Before sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, n);

    printf("After sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

void bucketSort(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    int bucketSize = max / n;
    int *buckets[n];

    for (int i = 0; i < n; i++) {
        buckets[i] = (int *)malloc(bucketSize * sizeof(int));
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < max / bucketSize; j++) {
            int index = arr[i] / bucketSize * max / bucketSize + j;
            buckets[index] = (int *)realloc(buckets[index], (j + 1) * sizeof(int));
            buckets[index][j] = arr[i];
        }
    }

    int k = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < max / bucketSize; j++) {
            for (int l = 0; l < buckets[i][j]; l++) {
                arr[k++] = buckets[i][j];
            }
        }
    }
}