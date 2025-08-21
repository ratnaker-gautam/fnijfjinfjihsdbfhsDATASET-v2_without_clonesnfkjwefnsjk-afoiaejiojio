//Falcon-180B DATASET v1.0 Category: Sorting ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

typedef struct {
    int data;
    int index;
} Element;

void swap(Element *a, Element *b) {
    int temp = a->data;
    a->data = b->data;
    b->data = temp;
}

int partition(Element *arr, int low, int high) {
    int pivot = arr[(low + high) / 2].data;
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j].data < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(Element *arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void printArray(Element *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Element arr[MAX_SIZE];
    int size = 0;

    while (size < MAX_SIZE) {
        int data = rand() % 1000;
        if (size == 0 || data!= arr[size - 1].data) {
            arr[size].data = data;
            arr[size].index = size;
            size++;
        }
    }

    printf("Before sorting:\n");
    printArray(arr, size);

    quickSort(arr, 0, size - 1);

    printf("After sorting:\n");
    printArray(arr, size);

    return 0;
}