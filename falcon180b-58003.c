//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000
#define INIT_SIZE 10
#define TRUE 1
#define FALSE 0

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void create(Array* arr) {
    arr->size = INIT_SIZE;
}

void insert(Array* arr, int val) {
    if (arr->size == MAX_SIZE) {
        printf("Error: Array is full.\n");
        return;
    }
    arr->data[arr->size] = val;
    arr->size++;
}

void delete(Array* arr, int val) {
    int i;
    for (i = 0; i < arr->size; i++) {
        if (arr->data[i] == val) {
            arr->data[i] = arr->data[arr->size - 1];
            arr->size--;
            return;
        }
    }
    printf("Error: Value not found.\n");
}

void search(Array* arr, int val) {
    int i;
    for (i = 0; i < arr->size; i++) {
        if (arr->data[i] == val) {
            printf("Value found at position %d.\n", i);
            return;
        }
    }
    printf("Value not found.\n");
}

void display(Array* arr) {
    int i;
    printf("Array: ");
    for (i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    Array arr;
    create(&arr);
    insert(&arr, 1);
    insert(&arr, 2);
    insert(&arr, 3);
    display(&arr);
    delete(&arr, 2);
    display(&arr);
    search(&arr, 3);
    search(&arr, 4);
    return 0;
}