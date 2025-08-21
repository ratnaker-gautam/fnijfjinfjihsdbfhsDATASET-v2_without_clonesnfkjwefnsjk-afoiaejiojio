//Falcon2-11B DATASET v1.0 Category: Data structures visualization ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int size;
    int capacity;
    int* data;
} Array;

void initArray(Array* arr) {
    arr->size = 0;
    arr->capacity = 10;
    arr->data = malloc(arr->capacity * sizeof(int));
    if (arr->data == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
}

void printArray(Array arr) {
    printf("Array: ");
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

void resizeArray(Array* arr) {
    int* newData = malloc(arr->capacity * 2 * sizeof(int));
    if (newData == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    for (int i = 0; i < arr->size; i++) {
        newData[i] = arr->data[i];
    }
    free(arr->data);
    arr->data = newData;
    arr->capacity *= 2;
}

void appendArray(Array* arr, int num) {
    if (arr->size == arr->capacity) {
        resizeArray(arr);
    }
    arr->data[arr->size] = num;
    arr->size++;
}

void deleteArray(Array* arr) {
    free(arr->data);
    arr->size = 0;
    arr->capacity = 10;
}

int main() {
    Array arr;
    initArray(&arr);
    printArray(arr);
    appendArray(&arr, 1);
    printArray(arr);
    appendArray(&arr, 2);
    printArray(arr);
    appendArray(&arr, 3);
    printArray(arr);
    appendArray(&arr, 4);
    printArray(arr);
    deleteArray(&arr);
    printArray(arr);
    return 0;
}