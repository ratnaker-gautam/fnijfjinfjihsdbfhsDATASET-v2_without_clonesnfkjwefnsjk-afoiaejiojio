//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100
#define BUCKET_SIZE 20

void bucketSort(int arr[], int n) {
    int i, j, k, temp, min_val, max_val;
    int buckets[BUCKET_SIZE];
    int *temp_arr;

    min_val = arr[0];
    max_val = arr[0];
    for (i = 1; i < n; i++) {
        if (arr[i] < min_val)
            min_val = arr[i];
        else if (arr[i] > max_val)
            max_val = arr[i];
    }

    for (i = 0; i < max_val - min_val + 1; i++) {
        buckets[i] = 0;
    }

    for (i = 0; i < n; i++) {
        j = (arr[i] - min_val) / (max_val - min_val);
        temp_arr = (int *) malloc(BUCKET_SIZE * sizeof(int));
        for (k = 0; k < BUCKET_SIZE; k++) {
            if (buckets[j] == BUCKET_SIZE) {
                temp_arr = (int *) realloc(temp_arr, (BUCKET_SIZE + 1) * sizeof(int));
                buckets[j] = BUCKET_SIZE;
                break;
            } else {
                temp_arr[buckets[j]] = arr[i];
                buckets[j]++;
            }
        }
        free(temp_arr);
    }

    for (i = 0; i < BUCKET_SIZE; i++) {
        for (j = 0; j < buckets[i]; j++) {
            printf("%d ", arr[i * (max_val - min_val) + j + min_val]);
        }
        printf("\n");
    }
}

int main() {
    int arr[] = {10, 5, 8, 9, 3, 1, 6, 4, 7, 2};
    int n = sizeof(arr) / sizeof(arr[0]);
    bucketSort(arr, n);
    return 0;
}