//Falcon-180B DATASET v1.0 Category: Sorting ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

typedef struct {
    int data;
    int index;
} Element;

void swap(Element* a, Element* b) {
    Element temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Element* arr, int low, int high) {
    int pivot = arr[(low + high) / 2].data;
    while (low <= high) {
        while (arr[low].data < pivot)
            low++;
        while (arr[high].data > pivot)
            high--;
        if (low <= high) {
            swap(&arr[low], &arr[high]);
            low++;
            high--;
        }
    }
    return low;
}

void quickSort(Element* arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void printArray(Element* arr, int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i].data);
    printf("\n");
}

int main() {
    Element arr[MAX_SIZE];
    int size;

    srand(time(0));
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i].data = rand() % 1000;
        arr[i].index = i;
    }

    size = MAX_SIZE;
    quickSort(arr, 0, size - 1);
    printf("Sorted array:\n");
    printArray(arr, size);

    return 0;
}