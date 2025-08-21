//Falcon-180B DATASET v1.0 Category: Sorting ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10000

int main() {
    int arr[MAX];
    int n, i;

    // Generate random integers between 1 and 10000
    srand(time(NULL));
    for (i = 0; i < MAX; i++) {
        arr[i] = rand() % 10000 + 1;
    }

    // Print the original array
    printf("Original array:\n");
    for (i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using Merge Sort
    mergeSort(arr, 0, MAX - 1);

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

// Merge Sort function
void mergeSort(int arr[], int left, int right) {
    int mid, i, j, k;

    if (left < right) {
        mid = (left + right) / 2;

        // Sort first and second halves
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        // Merge the sorted halves
        i = left;
        j = mid + 1;
        k = left;

        while (i <= mid && j <= right) {
            if (arr[i] <= arr[j]) {
                arr[k++] = arr[i++];
            } else {
                arr[k++] = arr[j++];
            }
        }

        while (i <= mid) {
            arr[k++] = arr[i++];
        }
    }
}