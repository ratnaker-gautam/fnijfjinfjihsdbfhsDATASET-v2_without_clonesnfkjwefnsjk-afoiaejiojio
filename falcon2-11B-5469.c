//Falcon2-11B DATASET v1.0 Category: Greedy Algorithms ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

int* min_heapify(int* arr, int i, int n) {
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    int smallest = i;

    if (l < n && arr[l] < arr[smallest]) {
        smallest = l;
    }

    if (r < n && arr[r] < arr[smallest]) {
        smallest = r;
    }

    if (smallest!= i) {
        int temp = arr[i];
        arr[i] = arr[smallest];
        arr[smallest] = temp;

        min_heapify(arr, smallest, n);
    }

    return arr;
}

void heap_sort(int* arr, int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        min_heapify(arr, i, n);
    }

    for (int i = n - 1; i >= 0; i--) {
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;

        n--;

        min_heapify(arr, 0, n);
    }
}

int main() {
    int arr[] = {10, 7, 5, 9, 3, 8, 6};
    int n = sizeof(arr) / sizeof(arr[0]);

    heap_sort(arr, n);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}