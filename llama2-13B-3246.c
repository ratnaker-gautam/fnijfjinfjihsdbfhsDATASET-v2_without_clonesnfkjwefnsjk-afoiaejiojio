//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX_ARRAY_SIZE 100

void sortArray(int arr[], int low, int high) {
    int i, j, temp;

    if (low < high) {
        // divide the array into two halves
        int mid = (low + high) / 2;
        sortArray(arr, low, mid);
        sortArray(arr, mid + 1, high);

        // combine the two halves and find the pivot
        i = low;
        j = mid + 1;
        while (i <= mid && j <= high) {
            if (arr[i] < arr[j]) {
                swap(&arr[i], &arr[j]);
                i++;
            }
        }

        // move the pivot to the first position
        swap(&arr[i - 1], &arr[0]);

        // move the first half to the right
        for (int k = i - 1; k >= low; k--) {
            swap(&arr[k + 1], &arr[k]);
        }
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    int arr[MAX_ARRAY_SIZE] = { 5, 2, 8, 3, 1, 6, 4 };
    int n = sizeof(arr) / sizeof(arr[0]);

    sortArray(arr, 0, n - 1);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}