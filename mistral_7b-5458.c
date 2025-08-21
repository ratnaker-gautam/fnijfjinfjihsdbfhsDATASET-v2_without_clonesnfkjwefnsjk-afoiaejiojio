//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100
#define ARRAY_TYPE int

typedef struct {
    ARRAY_TYPE arr[MAX_SIZE];
    int size;
} Array;

void swap(ARRAY_TYPE* a, ARRAY_TYPE* b) {
    ARRAY_TYPE temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Array* arr, int low, int high) {
    int pivot = arr->arr[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (arr->arr[j] <= pivot) {
            i++;
            swap(&arr->arr[i], &arr->arr[j]);
        }
    }
    swap(&arr->arr[i + 1], &arr->arr[high]);
    return (i + 1);
}

void quickSort(Array* arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void printArray(Array* arr) {
    printf("Array: ");
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->arr[i]);
    }
    printf("\n");
}

void generateRandomArray(Array* arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->arr[i] = rand() % 100;
    }
}

int main() {
    Array arr;
    arr.size = MAX_SIZE;

    generateRandomArray(&arr);
    printf("Unsorted Array:\n");
    printArray(&arr);

    quickSort(&arr, 0, arr.size - 1);
    printf("Sorted Array:\n");
    printArray(&arr);

    return 0;
}