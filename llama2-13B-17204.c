//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SORT_MAX 100

// Definition of the compare function
int compare(const void *a, const void *b) {
    int num_a = *(int *)a;
    int num_b = *(int *)b;
    if (num_a < num_b) return -1;
    if (num_a > num_b) return 1;
    return 0;
}

// Definition of the sorting function
void sort(int arr[SORT_MAX], int low, int high) {
    int mid = (low + high) / 2;
    if (low < high) {
        sort(arr, low, mid);
        sort(arr, mid + 1, high);
        merge(arr, low, mid, high);
    }
}

// Definition of the merging function
void merge(int arr[SORT_MAX], int low, int mid, int high) {
    int left[SORT_MAX], right[SORT_MAX];
    int i, j, k;

    // Merge the left and right halves
    for (i = low; i <= mid; i++) {
        left[i] = arr[i];
    }
    for (j = mid + 1; j <= high; j++) {
        right[j] = arr[j];
    }
    i = 0;
    j = 0;
    k = low;

    while (i < mid && j < high) {
        if (compare(left[i], right[j]) < 0) {
            arr[k] = left[i];
            i++;
        } else {
            arr[k] = right[j];
            j++;
        }
        k++;
    }
    while (i < mid) {
        arr[k] = left[i];
        i++;
        k++;
    }
    while (j < high) {
        arr[k] = right[j];
        j++;
        k++;
    }
}

int main() {
    int arr[SORT_MAX] = {42, 13, 21, 11, 7, 3, 2, 1};
    int n = sizeof(arr) / sizeof(arr[0]);

    // Sort the array
    sort(arr, 0, n - 1);

    // Print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}