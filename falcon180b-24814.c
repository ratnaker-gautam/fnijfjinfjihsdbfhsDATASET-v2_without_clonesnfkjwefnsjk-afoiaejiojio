//Falcon-180B DATASET v1.0 Category: Sorting ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

typedef struct {
    int value;
    int index;
} element;

void swap(element* a, element* b) {
    element temp = *a;
    *a = *b;
    *b = temp;
}

int partition(element arr[], int left, int right) {
    int pivot = arr[right].value;
    int i = left - 1;

    for (int j = left; j <= right - 1; j++) {
        if (arr[j].value < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[right]);
    return i + 1;
}

void quick_sort(element arr[], int left, int right) {
    if (left < right) {
        int pivot = partition(arr, left, right);
        quick_sort(arr, left, pivot - 1);
        quick_sort(arr, pivot + 1, right);
    }
}

void print_array(element arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    element arr[MAX_SIZE];
    int size = 0;

    while (size < MAX_SIZE) {
        int value = rand() % 1000;
        element e;
        e.value = value;
        e.index = size;
        if (size == 0 || value > arr[size - 1].value) {
            arr[size] = e;
            size++;
        }
    }

    quick_sort(arr, 0, size - 1);
    print_array(arr, size);

    return 0;
}