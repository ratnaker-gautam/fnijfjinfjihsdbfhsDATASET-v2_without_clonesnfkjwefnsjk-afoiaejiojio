//Falcon-180B DATASET v1.0 Category: Sorting ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

struct element {
    int data;
    int index;
};

void swap(struct element* a, struct element* b) {
    int temp = a->data;
    a->data = b->data;
    b->data = temp;
}

void quickSort(struct element* arr, int low, int high) {
    int i = low, j = high;
    struct element pivot = arr[(low + high) / 2];

    while (i <= j) {
        while (arr[i].data < pivot.data)
            i++;
        while (arr[j].data > pivot.data)
            j--;
        if (i <= j) {
            swap(&arr[i], &arr[j]);
            i++;
            j--;
        }
    }

    if (low < j)
        quickSort(arr, low, j);
    if (i < high)
        quickSort(arr, i, high);
}

void printArray(struct element* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int main() {
    struct element arr[MAX_SIZE];
    int size;

    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i].data = rand() % 100;
        arr[i].index = i;
    }

    size = sizeof(arr) / sizeof(arr[0]);
    quickSort(arr, 0, size - 1);
    printArray(arr, size);

    return 0;
}