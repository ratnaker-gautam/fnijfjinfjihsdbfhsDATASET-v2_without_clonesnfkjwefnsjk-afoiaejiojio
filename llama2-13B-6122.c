//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

void sort_array(int arr[], int n) {
    int i, j, temp;

    // Base case: If the length of the array is 1 or less, return
    if (n == 1) return;

    // Choose a pivot element from the array
    int pivot = arr[n / 2];

    // Partition the array into two subarrays: elements less than the pivot and
    // elements greater than the pivot
    for (i = 0; i < n; i++) {
        if (arr[i] < pivot) {
            // Move elements less than the pivot to the left of the pivot
            for (j = i + 1; j < n; j++) {
                if (arr[j] > pivot) {
                    temp = arr[j];
                    arr[j] = arr[i];
                    arr[i] = temp;
                }
            }
        } else {
            // Move elements greater than the pivot to the right of the pivot
            for (j = i + 1; j < n; j++) {
                if (arr[j] < pivot) {
                    temp = arr[j];
                    arr[j] = arr[i];
                    arr[i] = temp;
                }
            }
        }
    }

    // Recursively sort the two subarrays
    sort_array(arr, n / 2);
    sort_array(arr + (n / 2), n - (n / 2));
}

int main() {
    int arr[5] = {3, 6, 1, 8, 2};
    int n = sizeof(arr) / sizeof(arr[0]);

    sort_array(arr, n);

    // Print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}