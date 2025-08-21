//Falcon-180B DATASET v1.0 Category: Sorting ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define MAX_VALUE 1000

typedef struct {
    int data;
    int key;
} item_t;

void swap(item_t* a, item_t* b) {
    item_t temp = *a;
    *a = *b;
    *b = temp;
}

int partition(item_t* arr, int low, int high, int (*compare)(const void*, const void*)) {
    item_t pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (compare(&arr[j], &pivot) < 0) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(item_t* arr, int low, int high, int (*compare)(const void*, const void*)) {
    if (low < high) {
        int pi = partition(arr, low, high, compare);

        quickSort(arr, low, pi - 1, compare);
        quickSort(arr, pi + 1, high, compare);
    }
}

int compareInts(const void* a, const void* b) {
    int* ia = (int*) a;
    int* ib = (int*) b;
    return *ia - *ib;
}

void printArray(item_t* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    item_t arr[MAX_SIZE];
    int size = 0;

    while (size < MAX_SIZE) {
        int data = rand() % MAX_VALUE;
        int key = rand() % MAX_VALUE;
        if (size == 0 || key!= arr[size - 1].key) {
            arr[size].data = data;
            arr[size].key = key;
            size++;
        }
    }

    printf("Before Sorting:\n");
    printArray(arr, size);

    quickSort(arr, 0, size - 1, compareInts);

    printf("After Sorting by Data:\n");
    printArray(arr, size);

    quickSort(arr, 0, size - 1, compareInts);

    printf("After Sorting by Key:\n");
    printArray(arr, size);

    return 0;
}