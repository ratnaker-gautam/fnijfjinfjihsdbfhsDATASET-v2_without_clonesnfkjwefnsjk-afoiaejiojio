//Falcon-180B DATASET v1.0 Category: Sorting ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define MAX_VALUE 100000

typedef struct {
    int value;
    int index;
} element;

void swap(element* a, element* b) {
    element temp = *a;
    *a = *b;
    *b = temp;
}

int partition(element* arr, int low, int high) {
    element pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j].value <= pivot.value) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(element* arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void printArray(element* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    element arr[MAX_SIZE];
    int size = 0;

    while (size < MAX_SIZE) {
        int value = rand() % MAX_VALUE;
        if (value > 0) {
            arr[size].value = value;
            arr[size].index = size;
            size++;
        }
    }

    quickSort(arr, 0, size - 1);

    printf("Sorted array:\n");
    printArray(arr, size);

    return 0;
}