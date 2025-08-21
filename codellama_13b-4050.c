//Code Llama-13B DATASET v1.0 Category: Sorting ; Style: recursive
/*
 * Recursive Sorting Example Program
 *
 * Usage: ./recursive_sort <array_size>
 *
 * Example: ./recursive_sort 10
 *
 * Output: Sorted array
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void recursive_sort(int arr[], int start, int end) {
    if (start >= end) {
        return;
    }

    int mid = (start + end) / 2;
    recursive_sort(arr, start, mid);
    recursive_sort(arr, mid + 1, end);
    merge(arr, start, mid, end);
}

void merge(int arr[], int start, int mid, int end) {
    int i, j, k;
    int left_len = mid - start + 1;
    int right_len = end - mid;
    int left[left_len], right[right_len];

    for (i = 0; i < left_len; i++) {
        left[i] = arr[start + i];
    }
    for (j = 0; j < right_len; j++) {
        right[j] = arr[mid + 1 + j];
    }

    i = 0;
    j = 0;
    k = start;
    while (i < left_len && j < right_len) {
        if (left[i] <= right[j]) {
            arr[k] = left[i];
            i++;
        } else {
            arr[k] = right[j];
            j++;
        }
        k++;
    }

    while (i < left_len) {
        arr[k] = left[i];
        i++;
        k++;
    }
    while (j < right_len) {
        arr[k] = right[j];
        j++;
        k++;
    }
}

int main(int argc, char *argv[]) {
    int arr[atoi(argv[1])];
    int i;

    for (i = 0; i < atoi(argv[1]); i++) {
        arr[i] = rand() % 100;
    }

    recursive_sort(arr, 0, atoi(argv[1]) - 1);

    for (i = 0; i < atoi(argv[1]); i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}