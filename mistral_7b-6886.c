//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <limits.h>

#define MAX_NUM 1000000

typedef struct {
    int arr[MAX_NUM];
    int size;
} MyArray;

void init(MyArray *array) {
    array->size = 0;
    memset(array->arr, 0, sizeof(array->arr));
}

void push(MyArray *array, int value) {
    if (array->size == MAX_NUM) {
        fprintf(stderr, "Array is full.\n");
        exit(EXIT_FAILURE);
    }
    array->arr[array->size++] = value;
}

int pop(MyArray *array) {
    if (array->size == 0) {
        fprintf(stderr, "Array is empty.\n");
        exit(EXIT_FAILURE);
    }
    return array->arr[--array->size];
}

int main() {
    MyArray stack;
    init(&stack);

    for (int i = 0; i < 10000; i++) {
        push(&stack, i);
    }

    int sum = 0;
    for (int i = 0; i < 10000; i++) {
        sum += pop(&stack);
    }

    assert(sum == INT_MAX / 2);

    return 0;
}