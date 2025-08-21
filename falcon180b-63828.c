//Falcon-180B DATASET v1.0 Category: Sorting ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10000
#define MAX_VALUE 10000

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void generateRandomArray(Array* arr) {
    srand(time(0));
    for (int i = 0; i < MAX_SIZE; i++) {
        arr->data[i] = rand() % MAX_VALUE;
    }
    arr->size = MAX_SIZE;
}

void printArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void merge(Array* left, Array* right, Array* result) {
    int i = 0, j = 0, k = 0;
    while (i < left->size && j < right->size) {
        if (left->data[i] <= right->data[j]) {
            result->data[k++] = left->data[i++];
        } else {
            result->data[k++] = right->data[j++];
        }
    }
    while (i < left->size) {
        result->data[k++] = left->data[i++];
    }
    while (j < right->size) {
        result->data[k++] = right->data[j++];
    }
    result->size = k;
}

void mergeSort(Array* arr) {
    if (arr->size <= 1) {
        return;
    }
    int mid = arr->size / 2;
    Array left, right;
    left.size = mid;
    right.size = arr->size - mid;
    for (int i = 0; i < mid; i++) {
        left.data[i] = arr->data[i];
    }
    for (int i = mid; i < arr->size; i++) {
        right.data[i - mid] = arr->data[i];
    }
    mergeSort(&left);
    mergeSort(&right);
    merge(arr, &left, arr);
    merge(arr, &right, arr);
}

int main() {
    Array arr;
    generateRandomArray(&arr);
    printf("Before sorting:\n");
    printArray(&arr);
    mergeSort(&arr);
    printf("After sorting:\n");
    printArray(&arr);
    return 0;
}