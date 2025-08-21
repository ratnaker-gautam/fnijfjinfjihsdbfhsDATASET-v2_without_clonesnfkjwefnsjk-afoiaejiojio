//Falcon-180B DATASET v1.0 Category: Sorting ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000
#define RANGE 1000000000

int arr[SIZE];

void generate_array() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % RANGE;
    }
}

void print_array(int start, int end) {
    for (int i = start; i <= end; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int partition(int start, int end, int pivot) {
    int temp = arr[start];
    arr[start] = arr[end];
    arr[end] = temp;
    int store_index = start;
    for (int i = start; i < end; i++) {
        if (arr[i] <= pivot) {
            temp = arr[i];
            arr[i] = arr[store_index];
            arr[store_index] = temp;
            store_index++;
        }
    }
    temp = arr[store_index];
    arr[store_index] = arr[end];
    arr[end] = temp;
    return store_index;
}

void quick_sort(int start, int end) {
    if (start < end) {
        int pivot = arr[(start + end) / 2];
        int partition_index = partition(start, end, pivot);
        quick_sort(start, partition_index - 1);
        quick_sort(partition_index + 1, end);
    }
}

int main() {
    generate_array();
    printf("Unsorted array:\n");
    print_array(0, SIZE - 1);
    quick_sort(0, SIZE - 1);
    printf("\nSorted array:\n");
    print_array(0, SIZE - 1);
    return 0;
}