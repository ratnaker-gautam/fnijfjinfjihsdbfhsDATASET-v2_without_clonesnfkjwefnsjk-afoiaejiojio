//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

void bucket_sort(int arr[], int n) {
    int i, j, index;
    int *bucket[MAX_SIZE];

    // Initialize the buckets to empty
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = NULL;
    }

    // Place each element in the appropriate bucket
    for (i = 0; i < n; i++) {
        index = arr[i] * MAX_SIZE / n;
        if (bucket[index] == NULL) {
            bucket[index] = (int*) malloc(sizeof(int));
        }
        bucket[index] = (int*) realloc(bucket[index], sizeof(int) * (1 + *(int*) bucket[index]));
        *(int*) bucket[index] = arr[i];
    }

    // Concatenate the buckets to get the sorted array
    i = 0;
    for (j = 0; j < MAX_SIZE; j++) {
        if (bucket[j]!= NULL) {
            arr[i++] = *(int*) bucket[j];
        }
    }
}

int main() {
    int arr[] = {7, 2, 1, 6, 8, 5, 3, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucket_sort(arr, n);

    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}