//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void bucketSort(int arr[], int n) {
    int i, j, k, min_elem, max_elem;
    int *buckets[1000];

    // Create buckets
    for (i = 0; i < 1000; i++) {
        buckets[i] = (int *)malloc(sizeof(int));
    }

    // Put each element in its bucket
    min_elem = arr[0];
    max_elem = arr[0];
    for (i = 1; i < n; i++) {
        if (arr[i] < min_elem) {
            min_elem = arr[i];
            max_elem = i;
        }
        else if (arr[i] > max_elem) {
            max_elem = arr[i];
        }
        buckets[max_elem - min_elem + 1][i - min_elem + 1] = arr[i];
    }

    // Merge sorted buckets
    for (i = 0; i < 1000; i++) {
        for (j = 0; j < i; j++) {
            if (buckets[j][0] > buckets[j + 1][0]) {
                min_elem = buckets[j][0];
                max_elem = buckets[j][0];
                for (k = 0; k < 1000; k++) {
                    if (buckets[k][0] < min_elem) {
                        min_elem = buckets[k][0];
                    }
                    if (buckets[k][0] > max_elem) {
                        max_elem = buckets[k][0];
                    }
                }
                for (k = 0; k < 1000; k++) {
                    if (buckets[k][0] > min_elem) {
                        buckets[k][0] = buckets[k][0] - min_elem;
                    }
                    if (buckets[k][0] < max_elem) {
                        buckets[k][0] = buckets[k][0] + max_elem;
                    }
                }
                for (k = 0; k < 1000; k++) {
                    buckets[j][0] = buckets[j][0] + buckets[j + 1][0];
                }
            }
        }
    }

    // Copy elements back to original array
    for (i = 0; i < n; i++) {
        arr[i] = buckets[i][0];
    }

    // Free memory
    for (i = 0; i < 1000; i++) {
        free(buckets[i]);
    }
}

int main() {
    int arr[] = {10, 3, 6, 2, 1, 8, 9, 7, 5};
    int n = sizeof(arr) / sizeof(arr[0]);
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }
    bucketSort(arr, n);
    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}