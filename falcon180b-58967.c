//Falcon-180B DATASET v1.0 Category: Sorting ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    int index;
} Element;

void swap(Element arr[], int i, int j) {
    Element temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

void printArray(Element arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

void bubbleSort(Element arr[], int size) {
    int i, j;
    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - i - 1; j++) {
            if (arr[j].data > arr[j + 1].data) {
                swap(arr, j, j + 1);
            }
        }
    }
}

int main() {
    Element arr[MAX_SIZE];
    int size, i;

    // Fill array with random integers
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i].data = rand() % 100;
        arr[i].index = i;
    }

    // Print unsorted array
    printf("Unsorted Array:\n");
    printArray(arr, MAX_SIZE);

    // Bubble Sort
    size = MAX_SIZE;
    bubbleSort(arr, size);

    // Print sorted array
    printf("Sorted Array:\n");
    printArray(arr, size);

    return 0;
}