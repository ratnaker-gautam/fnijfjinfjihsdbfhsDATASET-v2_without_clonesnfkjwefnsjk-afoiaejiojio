//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

void bucketSort(int arr[], int n) {
    int i, j, k, temp;
    int *buckets[MAX_SIZE];

    for (i = 0; i < MAX_SIZE; i++) {
        buckets[i] = (int*)malloc(sizeof(int) * n);
    }

    for (i = 0; i < n; i++) {
        k = (arr[i] / MAX_SIZE) % MAX_SIZE;
        buckets[k][k % MAX_SIZE] = arr[i];
    }

    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (buckets[i][j]!= 0) {
                temp = buckets[i][j];
                buckets[i][j] = 0;
                for (k = i; k < MAX_SIZE; k++) {
                    buckets[k][j] += buckets[k][j];
                }
                buckets[MAX_SIZE - 1][j] += temp;
            }
        }
    }

    for (i = 0; i < n; i++) {
        arr[i] = buckets[arr[i] / MAX_SIZE][arr[i] % MAX_SIZE];
    }

    free(buckets[0]);
    for (i = 1; i < MAX_SIZE; i++) {
        free(buckets[i]);
    }
}

int main() {
    int arr[] = {7, 4, 2, 9, 1, 5, 8, 3, 6};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, n);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}