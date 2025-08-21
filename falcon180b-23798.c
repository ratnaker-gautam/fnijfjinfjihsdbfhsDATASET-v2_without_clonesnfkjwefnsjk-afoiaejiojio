//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000000
#define BUCKET_SIZE 100000

void bucket_sort(int *arr, int n) {
    int *bucket[MAX_SIZE];
    int i, j, k;

    // Create an empty bucket
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = NULL;
    }

    // Place each element in the appropriate bucket
    for (i = 0; i < n; i++) {
        k = arr[i] / BUCKET_SIZE;
        if (bucket[k] == NULL) {
            bucket[k] = (int *)malloc(BUCKET_SIZE * sizeof(int));
        }
        bucket[k][bucket_index(k, i)] = arr[i];
    }

    // Sort each bucket using insertion sort
    for (i = 0; i < MAX_SIZE; i++) {
        if (bucket[i]!= NULL) {
            insertion_sort(bucket[i], BUCKET_SIZE);
        }
    }

    // Merge the sorted buckets back into the original array
    i = 0;
    for (j = 0; j < MAX_SIZE; j++) {
        if (bucket[j]!= NULL) {
            for (k = 0; k < BUCKET_SIZE; k++) {
                arr[i++] = bucket[j][k];
            }
        }
    }
}

void insertion_sort(int *arr, int n) {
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

int bucket_index(int k, int i) {
    return i / BUCKET_SIZE * BUCKET_SIZE + k * BUCKET_SIZE;
}

int main() {
    int n, i;
    int *arr;

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    arr = (int *)malloc(n * sizeof(int));

    printf("Enter the elements: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    bucket_sort(arr, n);

    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}