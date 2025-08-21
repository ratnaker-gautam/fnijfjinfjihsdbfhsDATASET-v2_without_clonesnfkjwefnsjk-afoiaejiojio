//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_VALUE 1000000000

typedef struct {
    int data[MAX_SIZE];
    int size;
} IntArray;

void initArray(IntArray* arr) {
    arr->size = 0;
}

void addToArray(IntArray* arr, int value) {
    if (arr->size >= MAX_SIZE) {
        printf("Error: Array is full.\n");
        exit(1);
    }
    arr->data[arr->size++] = value;
}

int sumArray(IntArray* arr) {
    int sum = 0;
    for (int i = 0; i < arr->size; i++) {
        sum += arr->data[i];
    }
    return sum;
}

void printArray(IntArray* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    IntArray arr;
    initArray(&arr);

    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        int value = rand() % MAX_VALUE;
        addToArray(&arr, value);
    }

    printf("Array:\n");
    printArray(&arr);

    int sum = sumArray(&arr);
    printf("Sum: %d\n", sum);

    return 0;
}