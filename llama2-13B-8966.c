//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_NUMBER 42

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[low];
    int i = low + 1;
    for (int j = low + 1; j <= high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[low], arr[i - 1]);
    return i - 1;
}

int main() {
    srand(time(NULL));
    int arr[10] = {42, 21, 35, 19, 8, 27, 13, 23, 11, 7};
    int n = sizeof(arr) / sizeof(arr[0]);

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int pivot = arr[rand() % n];
    int low = 0, high = n - 1;

    while (low < high) {
        int mid = (low + high) / 2;
        if (arr[mid] <= pivot) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    printf("Pivot: %d\n", pivot);
    printf("Sorted array: ");
    for (int i = low; i <= high; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}