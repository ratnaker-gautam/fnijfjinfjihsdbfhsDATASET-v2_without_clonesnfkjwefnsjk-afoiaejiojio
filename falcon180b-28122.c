//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100

typedef struct {
    int arr[MAX_SIZE];
    int size;
} IntArray;

void initArray(IntArray* arr) {
    arr->size = 0;
}

void push(IntArray* arr, int value) {
    if (arr->size == MAX_SIZE) {
        printf("Error: Array is full\n");
        return;
    }
    arr->arr[arr->size++] = value;
}

int pop(IntArray* arr) {
    if (arr->size == 0) {
        printf("Error: Array is empty\n");
        return -1;
    }
    return arr->arr[--arr->size];
}

bool isEmpty(IntArray* arr) {
    return arr->size == 0;
}

bool isFull(IntArray* arr) {
    return arr->size == MAX_SIZE;
}

void printArray(IntArray* arr) {
    printf("Array: ");
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->arr[i]);
    }
    printf("\n");
}

int main() {
    IntArray arr;
    initArray(&arr);

    push(&arr, 10);
    push(&arr, 20);
    push(&arr, 30);
    push(&arr, 40);

    printArray(&arr);

    int poppedValue = pop(&arr);
    printf("Popped value: %d\n", poppedValue);

    printArray(&arr);

    if (isEmpty(&arr)) {
        printf("Array is empty\n");
    } else {
        printf("Array is not empty\n");
    }

    if (isFull(&arr)) {
        printf("Array is full\n");
    } else {
        printf("Array is not full\n");
    }

    return 0;
}