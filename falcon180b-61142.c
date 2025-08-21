//Falcon-180B DATASET v1.0 Category: Sorting ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000

typedef struct {
    int data;
    int index;
} Element;

void swap(Element arr[], int i, int j) {
    Element temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

int partition(Element arr[], int low, int high) {
    int pivot = arr[(low + high) / 2].data;
    Element temp = arr[(low + high) / 2];
    arr[(low + high) / 2] = arr[high];
    arr[high] = temp;

    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j].data <= pivot) {
            i++;
            swap(arr, i, j);
        }
    }
    swap(arr, i + 1, high);
    return (i + 1);
}

void quicksort(Element arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

void printArray(Element arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int main() {
    Element arr[SIZE];
    int i;

    srand(time(0));

    for (i = 0; i < SIZE; i++) {
        arr[i].data = rand() % 1000;
        arr[i].index = i;
    }

    quicksort(arr, 0, SIZE - 1);

    printf("Sorted array:\n");
    printArray(arr, SIZE);

    return 0;
}