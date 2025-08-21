//Falcon-180B DATASET v1.0 Category: Sorting ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

typedef struct {
    int data;
    int index;
} item;

void swap(item* a, item* b) {
    item temp = *a;
    *a = *b;
    *b = temp;
}

int partition(item arr[], int low, int high) {
    int pivot = arr[(int)(rand() % SIZE)].data;
    swap(&arr[low], &arr[(int)(rand() % SIZE)]);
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

void quicksort(item arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

int main() {
    item arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i].data = rand() % 100;
        arr[i].index = i;
    }
    srand(time(NULL));
    quicksort(arr, 0, SIZE - 1);
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i].data);
    }
    return 0;
}