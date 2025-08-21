//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: safe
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
    int pivot = arr[low];
    int i, j, temp;

    for (i = low + 1; i <= high; i++) {
        if (arr[i] < pivot) {
            j = i;
            while (j > low && arr[j - 1] > pivot) {
                swap(arr[j], arr[j - 1]);
                j--;
            }
            swap(arr[j], arr[i]);
        }
    }
    swap(arr[low], pivot);
}

int main() {
    srand(time(NULL));
    int arr[MAX_ARRAY_SIZE];
    int i, n = 0;

    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
        n++;
    }

    printf("Original array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    sort(arr, 0, n - 1);

    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}