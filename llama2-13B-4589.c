//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void sort(int arr[], int low, int high) {
    int i, j, pivot;

    if (low < high) {
        pivot = arr[low];
        i = low + 1;
        j = high;

        while (i <= j) {
            if (arr[i] <= pivot) {
                swap(&arr[i], &arr[j]);
                i++;
            } else {
                j--;
            }
        }
        sort(arr, low, j);
        sort(arr, i, high);
    }
}

int main() {
    int arr[MAX_LENGTH] = {65, 23, 42, 17, 88, 34, 91, 62, 19};
    int i, n = sizeof(arr) / sizeof(arr[0]);

    printf("Original Array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    sort(arr, 0, n - 1);

    printf("Sorted Array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}