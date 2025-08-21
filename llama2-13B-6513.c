//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void sort(int arr[], int low, int high) {
    if (low < high) {
        int pivot = partition(arr, low, high);
        sort(arr, low, pivot - 1);
        sort(arr, pivot + 1, high);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[low];
    int i = low + 1;
    for (int j = low + 1; j <= high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i], arr[low]);
    return i;
}

int main() {
    srand(time(NULL));
    int arr[MAX_ARRAY_SIZE] = {0};
    int i, j, n = sizeof(arr) / sizeof(arr[0]);

    for (i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    sort(arr, 0, n - 1);

    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}