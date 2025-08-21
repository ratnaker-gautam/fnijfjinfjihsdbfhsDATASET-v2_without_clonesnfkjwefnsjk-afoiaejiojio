//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    int arr[1000];
    int size;
} Array;

void merge(Array arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = arr.size - right - 1;

    int L[n1], R[n2];

    for (int i = 0; i < n1; i++)
        L[i] = arr.arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr.arr[right + j + 1];

    int i = 0;
    int j = 0;
    int k = left;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr.arr[k] = L[i];
            i++;
        } else {
            arr.arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr.arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr.arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(Array *arr) {
    if (arr->size <= 1)
        return;

    int mid = arr->size / 2;
    Array left = {.size = mid + 1};
    Array right = {.size = arr->size - mid};

    memcpy(left.arr, arr->arr, mid * sizeof(int));
    memcpy(right.arr, arr->arr + mid, (arr->size - mid) * sizeof(int));

    mergeSort(&left);
    mergeSort(&right);
    merge(*arr, 0, mid, mid + 1);
}

void printArray(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.arr[i]);
    }
    printf("\n");
}

int main() {
    Array arr = {{5, 2, 8, 3, 6, 1, 7, 4}, 8};

    mergeSort(&arr);
    printArray(arr);

    return 0;
}