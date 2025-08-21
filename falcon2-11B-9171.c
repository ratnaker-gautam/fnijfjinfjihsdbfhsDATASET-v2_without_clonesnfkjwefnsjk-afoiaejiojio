//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: beginner-friendly
#include <stdio.h>

// Function to sort elements in a given array
void bucketSort(int arr[], int n) {
    // Find maximum element in the array
    int max = arr[0];
    for (int i = 1; i < n; i++)
        if (arr[i] > max)
            max = arr[i];

    // Create buckets of size'max+1'
    int buckets[max+1];
    for (int i = 0; i < max+1; i++)
        buckets[i] = 0;

    // Put elements into the buckets
    for (int i = 0; i < n; i++)
        buckets[arr[i]]++;

    // Sort elements in each bucket
    for (int i = 1; i < max+1; i++)
        for (int j = 0; j < buckets[i]; j++)
            for (int k = j+1; k < buckets[i]+1; k++) {
                int temp = arr[k];
                arr[k] = arr[j];
                arr[j] = temp;
            }

    // Combine sorted buckets back into the original array
    for (int i = 0; i < max+1; i++)
        for (int j = 0; j < buckets[i]; j++)
            arr[buckets[i]-j] = i;
}

int main() {
    int arr[] = {64, 25, 12, 22, 11, 90};
    int n = sizeof(arr)/sizeof(arr[0]);

    printf("Unsorted array:\n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    bucketSort(arr, n);

    printf("\nSorted array:\n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    return 0;
}