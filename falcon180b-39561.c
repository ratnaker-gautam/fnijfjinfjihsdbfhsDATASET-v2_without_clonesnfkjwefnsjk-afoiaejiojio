//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

void bucket_sort(int arr[], int size) {
    int i, j, n;
    int *bucket[MAX_SIZE];

    // Initialize all buckets to empty
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = NULL;
    }

    // Place each element in a bucket
    for (i = 0; i < size; i++) {
        n = arr[i] * MAX_SIZE;
        if (bucket[n] == NULL) {
            bucket[n] = (int *)malloc(sizeof(int));
            *bucket[n] = arr[i];
        } else {
            bucket[n] = (int *)realloc(bucket[n], sizeof(int) * 2);
            *(bucket[n] + 1) = arr[i];
        }
    }

    // Concatenate all buckets back into the array
    i = 0;
    for (j = 0; j < MAX_SIZE; j++) {
        if (bucket[j]!= NULL) {
            for (n = 0; n < 2; n++) {
                arr[i++] = *(bucket[j] + n);
            }
            free(bucket[j]);
            bucket[j] = NULL;
        }
    }
}

int main() {
    int arr[] = {5, 3, 8, 1, 9, 2, 7, 6, 4};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    bucket_sort(arr, size);

    printf("\nAfter sorting:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}