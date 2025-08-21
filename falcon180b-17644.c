//Falcon-180B DATASET v1.0 Category: Sorting ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define MIN_VALUE 1
#define MAX_VALUE 1000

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

int partition(element arr[], int low, int high) {
    int pivot = arr[(low + high) / 2].data;
    element temp = arr[(low + high) / 2];
    arr[(low + high) / 2] = arr[high];
    arr[high] = temp;
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        if (arr[j].data <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quick_sort(element arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

void generate_array(element arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i].data = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
        arr[i].index = i;
    }
}

void print_array(element arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int main() {
    element arr[MAX_SIZE];
    int size = MAX_SIZE;
    generate_array(arr, size);
    print_array(arr, size);
    quick_sort(arr, 0, size - 1);
    print_array(arr, size);
    return 0;
}