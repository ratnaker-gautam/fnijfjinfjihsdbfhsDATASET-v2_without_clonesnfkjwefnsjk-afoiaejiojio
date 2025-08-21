//Falcon-180B DATASET v1.0 Category: Sorting ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

struct node {
    int data;
    int index;
};

void swap(struct node *a, struct node *b) {
    int temp = a->data;
    a->data = b->data;
    b->data = temp;

    temp = a->index;
    a->index = b->index;
    b->index = temp;
}

int partition(struct node *arr, int low, int high) {
    struct node pivot = arr[high];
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

void quickSort(struct node *arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void printArray(struct node *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int main() {
    struct node arr[MAX_SIZE];
    int size;

    srand(time(NULL));
    size = rand() % MAX_SIZE + 1;

    for (int i = 0; i < size; i++) {
        arr[i].data = rand() % 100;
        arr[i].index = i;
    }

    quickSort(arr, 0, size - 1);
    printf("Sorted array: ");
    printArray(arr, size);

    return 0;
}