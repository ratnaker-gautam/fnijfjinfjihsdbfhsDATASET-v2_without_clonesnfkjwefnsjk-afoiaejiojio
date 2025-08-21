//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SORT_AGAIN 1
#define SORT_DONE 0

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void sort(int arr[], int low, int high) {
    int i, j, temp;

    if (low < high) {
        int mid = (low + high) / 2;

        if (arr[mid] > arr[low]) {
            swap(&arr[low], &arr[mid]);
            sort(arr, low, mid - 1);
            sort(arr, mid + 1, high);
            return;
        }

        if (arr[mid] < arr[low]) {
            swap(&arr[low], &arr[mid]);
            sort(arr, low, mid - 1);
            return;
        }
    }

    return;
}

int main() {
    int arr[10] = { 42, 21, 13, 7, 2, 1, 3, 6, 5, 8 };
    int i;

    for (i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");

    sort(arr, 0, 9);

    for (i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");

    return SORT_DONE;
}