//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

void bucketSort(int arr[], int n) {
    int i, j, min, max, range, *temp;
    int *bucket[MAX_SIZE];

    // Find the minimum and maximum values in the array
    min = arr[0];
    max = arr[0];
    for (i = 1; i < n; i++) {
        if (arr[i] < min) {
            min = arr[i];
        } else if (arr[i] > max) {
            max = arr[i];
        }
    }

    // Calculate the range of values in the array
    range = max - min + 1;

    // Create an empty bucket array
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = NULL;
    }

    // Place each element in the correct bucket
    for (i = 0; i < n; i++) {
        j = (arr[i] - min) / range;
        if (bucket[j] == NULL) {
            bucket[j] = (int *) malloc(sizeof(int));
            temp = bucket[j];
        } else {
            temp = bucket[j];
        }
        temp = (int *) realloc(temp, sizeof(int) * (1 + *(int *) temp));
        *(int *) temp = arr[i];
        bucket[j] = temp;
    }

    // Concatenate the sorted buckets back into the original array
    i = 0;
    for (j = 0; j < MAX_SIZE; j++) {
        if (bucket[j]!= NULL) {
            arr[i++] = *(int *) bucket[j];
            temp = bucket[j];
            bucket[j] = NULL;
            free(temp);
        }
    }
}

int main() {
    int arr[] = { 5, 3, 8, 1, 6, 2, 7, 4 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    bucketSort(arr, n);

    printf("\nSorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}