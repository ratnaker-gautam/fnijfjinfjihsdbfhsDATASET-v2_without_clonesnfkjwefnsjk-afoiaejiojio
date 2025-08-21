//Falcon-180B DATASET v1.0 Category: Sorting ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MIN_VALUE 1
#define MAX_VALUE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void initArray(Array *array) {
    array->size = 0;
}

void addElement(Array *array, int value) {
    if (array->size >= MAX_SIZE) {
        printf("Array is full. Cannot add element.\n");
        return;
    }
    array->data[array->size++] = value;
}

void printArray(Array array) {
    printf("Array: ");
    for (int i = 0; i < array.size; i++) {
        printf("%d ", array.data[i]);
    }
    printf("\n");
}

void bubbleSort(Array array) {
    int temp;
    for (int i = 0; i < array.size - 1; i++) {
        for (int j = 0; j < array.size - i - 1; j++) {
            if (array.data[j] > array.data[j + 1]) {
                temp = array.data[j];
                array.data[j] = array.data[j + 1];
                array.data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array array;
    initArray(&array);

    for (int i = 0; i < 10; i++) {
        int value = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
        addElement(&array, value);
    }

    printf("Before sorting:\n");
    printArray(array);

    bubbleSort(array);

    printf("After sorting:\n");
    printArray(array);

    return 0;
}