//Falcon-180B DATASET v1.0 Category: Sorting ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100000

typedef struct {
    int arr[MAX_SIZE];
    int n;
} Array;

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

int partition(Array* arr, int start, int end) {
    int pivot = arr->arr[end];
    int i = start - 1;

    for (int j = start; j <= end - 1; j++) {
        if (arr->arr[j] < pivot) {
            i++;
            swap(&arr->arr[i], &arr->arr[j]);
        }
    }

    swap(&arr->arr[i + 1], &arr->arr[end]);
    return i + 1;
}

void quicksort(Array* arr, int start, int end) {
    if (start < end) {
        int p = partition(arr, start, end);

        quicksort(arr, start, p - 1);
        quicksort(arr, p + 1, end);
    }
}

void printarray(Array* arr) {
    for (int i = 0; i < arr->n; i++) {
        printf("%d ", arr->arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Array arr;
    arr.n = rand() % MAX_SIZE + 1;

    for (int i = 0; i < arr.n; i++) {
        arr.arr[i] = rand() % 100;
    }

    printf("Before sorting:\n");
    printarray(&arr);

    quicksort(&arr, 0, arr.n - 1);

    printf("After sorting:\n");
    printarray(&arr);

    return 0;
}