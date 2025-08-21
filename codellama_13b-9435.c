//Code Llama-13B DATASET v1.0 Category: Sorting ; Style: scalable
/*
 * A scalable sorting example program in C
 */

#include <stdio.h>
#include <stdlib.h>

void bubble_sort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void merge_sort(int arr[], int n) {
    if (n > 1) {
        int mid = n / 2;
        int left[mid], right[n - mid];
        for (int i = 0; i < mid; i++) {
            left[i] = arr[i];
        }
        for (int i = mid; i < n; i++) {
            right[i - mid] = arr[i];
        }
        merge_sort(left, mid);
        merge_sort(right, n - mid);
        merge(left, mid, right, n - mid, arr);
    }
}

void merge(int left[], int mid, int right[], int n, int arr[]) {
    int i = 0, j = 0, k = 0;
    while (i < mid && j < n) {
        if (left[i] <= right[j]) {
            arr[k++] = left[i++];
        } else {
            arr[k++] = right[j++];
        }
    }
    while (i < mid) {
        arr[k++] = left[i++];
    }
    while (j < n) {
        arr[k++] = right[j++];
    }
}

int main() {
    int arr[] = {3, 2, 1, 5, 6, 4};
    int n = sizeof(arr) / sizeof(arr[0]);
    bubble_sort(arr, n);
    printf("Bubble sort: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    merge_sort(arr, n);
    printf("Merge sort: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}