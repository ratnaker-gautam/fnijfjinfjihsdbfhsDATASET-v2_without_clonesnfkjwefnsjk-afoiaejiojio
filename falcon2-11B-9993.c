//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

// Function to sort the array using bucket sort
void bucketSort(int arr[], int n) {
    int buckets[1000], i, j, k, min_el, max_el;
    int temp[n];

    // Create buckets and store keys in them
    for (i = 0; i < 1000; i++) {
        buckets[i] = 0;
    }

    for (i = 0; i < n; i++) {
        min_el = arr[i];
        max_el = arr[i];
        for (j = i + 1; j < n; j++) {
            if (arr[j] < min_el) {
                min_el = arr[j];
            } else if (arr[j] > max_el) {
                max_el = arr[j];
            }
        }
        if (min_el < max_el) {
            for (j = 0; j < n; j++) {
                if (arr[j] >= min_el && arr[j] <= max_el) {
                    buckets[arr[j] - min_el]++;
                }
            }
        }
    }

    // Fill the buckets with keys
    for (i = 0; i < 1000; i++) {
        for (j = 0; j < buckets[i]; j++) {
            temp[j] = i;
        }
    }

    // Merge the elements of each bucket into the sorted array
    for (i = 0; i < n; i++) {
        for (j = 0; j < buckets[i]; j++) {
            arr[i] = temp[j];
        }
    }
}

int main() {
    int arr[] = {64, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    bucketSort(arr, n);

    printf("Sorted array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}