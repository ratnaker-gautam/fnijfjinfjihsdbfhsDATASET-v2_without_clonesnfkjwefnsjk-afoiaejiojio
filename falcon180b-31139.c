//Falcon-180B DATASET v1.0 Category: Sorting ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    int index;
} element;

void swap(element* a, element* b) {
    int temp = a->data;
    a->data = b->data;
    b->data = temp;

    temp = a->index;
    a->index = b->index;
    b->index = temp;
}

int partition(element* arr, int low, int high) {
    int pivot = arr[high].data;
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (arr[j].data < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quicksort(element* arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

void printarray(element* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    element arr[MAX_SIZE];
    int size = 0;

    for (int i = 0; i < MAX_SIZE; i++) {
        int num = rand() % 100;
        if (num!= 0) {
            arr[i].data = num;
            arr[i].index = i;
            size++;
        }
    }

    printf("Before sorting:\n");
    printarray(arr, size);

    quicksort(arr, 0, size - 1);

    printf("After sorting:\n");
    printarray(arr, size);

    return 0;
}