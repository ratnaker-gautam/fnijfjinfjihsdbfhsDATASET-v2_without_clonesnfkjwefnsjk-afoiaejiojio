//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: relaxed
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
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[low], arr[i - 1]);
    return i - 1;
}

int main() {
    srand(time(NULL));
    int arr[10] = {3, 1, 2, 6, 4, 8, 5, 7, 9, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int pivot = MAGIC_NUMBER;
    int low = 0;
    int high = n - 1;

    while (low < high) {
        int mid = (low + high) / 2;
        if (arr[mid] < pivot) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    printf("sorted array: \n");
    for (int i = low; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}