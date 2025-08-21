//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_SIZE 10000

typedef struct {
    int arr[MAX_SIZE];
    int size;
} MyArray;

void initialize(MyArray* array) {
    array->size = 0;
    memset(array->arr, 0, sizeof(array->arr));
}

void push(MyArray* array, int value) {
    if (array->size == MAX_SIZE) {
        fprintf(stderr, "Array is full.\n");
        return;
    }
    array->arr[array->size] = value;
    array->size++;
}

int pop(MyArray* array) {
    if (array->size == 0) {
        fprintf(stderr, "Array is empty.\n");
        return -1;
    }
    int value = array->arr[--array->size];
    return value;
}

int main() {
    MyArray stack;
    initialize(&stack);
    clock_t start = clock();
    for (int i = 0; i < 100000; i++) {
        push(&stack, i);
    }
    clock_t end = clock();
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken to push 100000 elements into the stack: %.9f seconds\n", time_taken);

    initialize(&stack);
    start = clock();
    for (int i = 0; i < 100000; i++) {
        pop(&stack);
    }
    end = clock();
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken to pop 100000 elements from the stack: %.9f seconds\n", time_taken);

    return 0;
}