//Falcon-180B DATASET v1.0 Category: Sorting ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define MAX_VALUE 1000

typedef struct {
    int data;
    int index;
} Element;

void swap(Element* a, Element* b) {
    int temp = a->data;
    a->data = b->data;
    b->data = temp;
}

int partition(Element* arr, int low, int high) {
    Element pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j].data < pivot.data) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(Element* arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void printArray(Element* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int main() {
    Element arr[MAX_SIZE];
    int size = 0;

    srand(time(NULL));

    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i].data = rand() % MAX_VALUE;
        arr[i].index = i;
        size++;
    }

    quickSort(arr, 0, size - 1);

    printf("Before sorting:\n");
    printArray(arr, size);

    printf("After sorting:\n");
    printArray(arr, size);

    return 0;
}