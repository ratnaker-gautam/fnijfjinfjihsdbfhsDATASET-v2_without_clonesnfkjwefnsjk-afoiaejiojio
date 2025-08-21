//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

void bucketSort(int arr[], int size) {
    int i, j, k, temp;
    int *bucket[MAX_SIZE];

    // Initialize all buckets to empty
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = NULL;
    }

    // Place each element in its respective bucket
    for (i = 0; i < size; i++) {
        k = arr[i] * MAX_SIZE / size;
        if (bucket[k] == NULL) {
            bucket[k] = malloc(sizeof(int));
            bucket[k][0] = arr[i];
        } else {
            temp = realloc(bucket[k], sizeof(int) * (j + 1));
            if (temp == NULL) {
                printf("Memory error\n");
                exit(0);
            }
            bucket[k] = temp;
            bucket[k][j] = arr[i];
            j++;
        }
    }

    // Merge the buckets back into the original array
    i = 0;
    for (k = 0; k < MAX_SIZE; k++) {
        if (bucket[k]!= NULL) {
            for (j = 0; j < size; j++) {
                arr[i++] = bucket[k][j];
            }
        }
    }
}

int main() {
    int arr[] = { 5, 3, 8, 2, 7, 4, 1, 6 };
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    bucketSort(arr, size);

    printf("\nSorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}