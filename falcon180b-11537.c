//Falcon-180B DATASET v1.0 Category: Sorting ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

typedef struct {
    int data;
    int index;
} node_t;

void swap(node_t* a, node_t* b) {
    node_t temp = *a;
    *a = *b;
    *b = temp;
}

int partition(node_t* arr, int low, int high) {
    node_t pivot = arr[high];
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

void quick_sort(node_t* arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(NULL));
    node_t arr[MAX_SIZE];

    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i].data = rand() % 1000;
        arr[i].index = i;
    }

    quick_sort(arr, 0, MAX_SIZE - 1);

    printf("Sorted array:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");

    return 0;
}