//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: expert-level
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void print_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(Array *array) {
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = 0; j < array->size - i - 1; j++) {
            if (array->data[j] > array->data[j + 1]) {
                swap(&array->data[j], &array->data[j + 1]);
            }
        }
    }
}

int binary_search(Array *array, int key) {
    int low = 0;
    int high = array->size - 1;

    while (low <= high) {
        int mid = (low + high) / 2;

        if (array->data[mid] == key) {
            return mid;
        } else if (array->data[mid] < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}

int main() {
    Array array;
    array.size = 10;

    for (int i = 0; i < array.size; i++) {
        array.data[i] = rand() % 100;
    }

    printf("Unsorted array: ");
    print_array(&array);

    bubble_sort(&array);

    printf("Sorted array: ");
    print_array(&array);

    int key = 50;
    int index = binary_search(&array, key);

    if (index == -1) {
        printf("Key not found\n");
    } else {
        printf("Key found at index %d\n", index);
    }

    return 0;
}