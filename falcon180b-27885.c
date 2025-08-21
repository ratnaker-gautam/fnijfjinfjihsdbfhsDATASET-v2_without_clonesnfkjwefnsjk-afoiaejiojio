//Falcon-180B DATASET v1.0 Category: Sorting ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10000

typedef struct {
    int data;
    int index;
} element;

void swap(element* a, element* b) {
    element temp = *a;
    *a = *b;
    *b = temp;
}

void insertion_sort(element* arr, int size) {
    for (int i = 1; i < size; i++) {
        element key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].data > key.data) {
            swap(&arr[j], &arr[j + 1]);
            j--;
        }
        arr[j + 1] = key;
    }
}

void merge(element* arr, int left, int mid, int right) {
    element temp[right - left + 1];
    int i = left, j = mid + 1, k = 0;
    while (i <= mid && j <= right) {
        if (arr[i].data <= arr[j].data) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }
    while (i <= mid) {
        temp[k++] = arr[i++];
    }
    while (j <= right) {
        temp[k++] = arr[j++];
    }
    for (i = left; i <= right; i++) {
        arr[i] = temp[i - left];
    }
}

void merge_sort(element* arr, int left, int right) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    merge_sort(arr, left, mid);
    merge_sort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

void generate_random_array(element* arr, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i].data = rand() % 100;
        arr[i].index = i;
    }
}

int main() {
    element arr[MAX_SIZE];
    int size = 10;
    generate_random_array(arr, size);
    printf("Unsorted array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
    insertion_sort(arr, size);
    printf("Sorted array (insertion sort):\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
    merge_sort(arr, 0, size - 1);
    printf("Sorted array (merge sort):\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
    return 0;
}