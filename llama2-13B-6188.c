//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SORT_ARRAY_SIZE 10

void sort_array(int arr[SORT_ARRAY_SIZE], int low, int high);

int main() {
    int arr[SORT_ARRAY_SIZE] = {8, 3, 2, 1, 6, 4};
    int low = 0;
    int high = SORT_ARRAY_SIZE - 1;

    srand(time(NULL));

    printf("Before sorting: ");
    for (int i = low; i <= high; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    sort_array(arr, low, high);

    printf("After sorting: ");
    for (int i = low; i <= high; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

void sort_array(int arr[], int low, int high) {
    int pivot = (low + high) / 2;
    int i = low;
    int j = high;

    while (i <= j) {
        if (arr[i] <= arr[pivot]) {
            swap(arr[i], arr[j]);
            i++;
            j--;
        }
    }

    if (i <= j) {
        sort_array(arr, low, i - 1);
        sort_array(arr, j + 1, high);
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}