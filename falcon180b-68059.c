//Falcon-180B DATASET v1.0 Category: Sorting ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MIN_SIZE 1

typedef struct {
    int data;
    int index;
} Node;

void swap(Node* a, Node* b) {
    int temp = a->data;
    a->data = b->data;
    b->data = temp;
    temp = a->index;
    a->index = b->index;
    b->index = temp;
}

int partition(Node arr[], int low, int high) {
    int pivot = arr[(int)rand() % (high - low + 1) + low].data;
    Node temp = arr[high];
    arr[high] = arr[low];
    arr[low] = temp;
    int storeIndex = low;
    for (int i = low; i <= high - 1; i++) {
        if (arr[i].data < pivot) {
            swap(&arr[i], &arr[storeIndex]);
            storeIndex++;
        }
    }
    swap(&arr[storeIndex], &arr[high]);
    return storeIndex;
}

void quickSort(Node arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void printArray(Node arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int size = (int)rand() % (MAX_SIZE - MIN_SIZE + 1) + MIN_SIZE;
    Node arr[size];
    for (int i = 0; i < size; i++) {
        arr[i].data = (int)rand() % 100;
        arr[i].index = i;
    }
    quickSort(arr, 0, size - 1);
    printf("Sorted array:\n");
    printArray(arr, size);
    return 0;
}