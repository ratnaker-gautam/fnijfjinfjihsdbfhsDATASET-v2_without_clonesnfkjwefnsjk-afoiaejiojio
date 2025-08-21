//Falcon-180B DATASET v1.0 Category: Sorting ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

typedef struct {
    int data;
    int index;
} element;

void swap(element* a, element* b) {
    element temp = *a;
    *a = *b;
    *b = temp;
}

int partition(element arr[], int low, int high) {
    int pivot = arr[(int)rand() % (high - low + 1) + low].data;
    element temp = arr[high];
    arr[high] = arr[low];
    arr[low] = temp;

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

void quicksort(element arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

void printarray(element arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    element arr[MAX_SIZE];
    int size = 0;

    // Generate random integers
    for (int i = 0; i < MAX_SIZE; i++) {
        int num = rand() % 100;
        if (!num) {
            continue;
        }
        arr[size].data = num;
        arr[size].index = i;
        size++;
    }

    // Sort the array
    quicksort(arr, 0, size - 1);

    // Print the sorted array
    printf("Sorted array:\n");
    printarray(arr, size);

    return 0;
}