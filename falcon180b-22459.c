//Falcon-180B DATASET v1.0 Category: Sorting ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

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
    int pivot = arr[(int) rand() % MAX_SIZE].data;
    swap(&arr[high], &arr[low]);
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j].data < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quicksort(element* arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

void print_array(element* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    element arr[MAX_SIZE];

    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i].data = rand() % 100;
        arr[i].index = i;
    }

    quicksort(arr, 0, MAX_SIZE - 1);

    printf("Sorted array:\n");
    print_array(arr, MAX_SIZE);

    return 0;
}