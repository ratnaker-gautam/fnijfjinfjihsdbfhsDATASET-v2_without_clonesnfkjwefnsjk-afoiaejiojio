//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 1000000

void bucket_sort(int arr[], int n) {
    int i, j, index;
    int *bucket[MAX_SIZE];
    int size = (int) pow(2, ceil(log2(n)));

    for (i = 0; i < size; i++) {
        bucket[i] = (int *) malloc(MAX_SIZE * sizeof(int));
    }

    for (i = 0; i < n; i++) {
        index = arr[i] * size;
        if (index >= size) {
            index = size - 1;
        }
        bucket[index] = (int *) realloc(bucket[index], (index + 1) * sizeof(int));
        bucket[index][index] = arr[i];
    }

    for (i = 0; i < size; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (bucket[i][j]) {
                arr[index++] = bucket[i][j];
            }
        }
    }
}

int main() {
    int i, n;

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter the elements:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    bucket_sort(arr, n);

    printf("Sorted array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}