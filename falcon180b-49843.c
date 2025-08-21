//Falcon-180B DATASET v1.0 Category: Sorting ; Style: post-apocalyptic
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
    Element temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Element array[], int low, int high) {
    Element pivot = array[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (array[j].data < pivot.data) {
            i++;
            swap(&array[i], &array[j]);
        }
    }

    swap(&array[i + 1], &array[high]);
    return i + 1;
}

void quickSort(Element array[], int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);

        quickSort(array, low, pi - 1);
        quickSort(array, pi + 1, high);
    }
}

void printArray(Element array[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Element array[MAX_SIZE];
    int size = 0;

    while (size < MAX_SIZE) {
        int value = rand() % MAX_VALUE;
        Element element = {value, size};
        array[size++] = element;
    }

    quickSort(array, 0, size - 1);

    printf("Sorted array:\n");
    printArray(array, size);

    return 0;
}