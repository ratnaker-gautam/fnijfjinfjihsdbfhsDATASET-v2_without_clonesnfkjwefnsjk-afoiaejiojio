//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void bucketSort(int arr[], int n) {
    int i, j;
    int *bucket[MAX]; // array of buckets

    // Create n empty buckets
    for (i = 0; i < MAX; i++)
        bucket[i] = NULL;

    // Put each element in a bucket
    for (i = 0; i < n; i++) {
        int index = arr[i] * MAX / (MAX - 1); // Calculate index for current element
        if (bucket[index] == NULL) {
            bucket[index] = (int *)malloc(sizeof(int)); // Allocate memory for new bucket
            bucket[index][0] = arr[i]; // Add element to bucket
        }
        else {
            int *temp = (int *)realloc(bucket[index], sizeof(int) * (j + 2)); // Reallocate memory for bucket
            temp[j++] = arr[i]; // Add element to bucket
        }
    }

    // Concatenate all buckets back into array
    i = 0;
    for (j = 0; j < MAX; j++) {
        if (bucket[j]!= NULL) {
            while (bucket[j][i]!= 0) {
                arr[i++] = bucket[j][i]; // Add elements from bucket to array
            }
        }
    }
}

int main() {
    int arr[] = {10, 7, 8, 9, 1, 5};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    bucketSort(arr, n);

    printf("\nAfter sorting:\n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    return 0;
}