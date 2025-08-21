//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ELEMENTS 100
#define ELEMENT_SIZE sizeof(struct element)

typedef struct element {
    int value;
    char name[20];
} element;

void print_array(element arr[], int size) {
    for (int i = 0; i < size; ++i) {
        printf("%d. %s = %d\n", i + 1, arr[i].name, arr[i].value);
    }
}

int partition(element arr[], int left, int right) {
    int pivot_index = right;
    int i = left;

    for (; i < right; ++i) {
        if (strcmp(arr[i].name, arr[pivot_index].name) < 0) {
            int temp = i;

            for (int j = i + 1; j < right; ++j) {
                if (strcmp(arr[j].name, arr[i].name) > 0) {
                    temp = j;
                }
            }

            if (temp != i) {
                element temp_element = arr[i];
                arr[i] = arr[temp];
                arr[temp] = temp_element;
            }
        }
    }

    int temp_index = i;
    element temp_element = arr[pivot_index];
    arr[pivot_index] = arr[temp_index];
    arr[temp_index] = temp_element;

    return temp_index;
}

void quick_sort(element arr[], int left, int right) {
    if (left < right) {
        int pivot_index = partition(arr, left, right);
        quick_sort(arr, left, pivot_index - 1);
        quick_sort(arr, pivot_index + 1, right);
    }
}

int main(void) {
    srand(time(NULL));

    element array[MAX_ELEMENTS];

    for (int i = 0; i < MAX_ELEMENTS; ++i) {
        sprintf(array[i].name, "Element %d", i + 1);
        array[i].value = rand() % 100;
    }

    printf("Unsorted array:\n");
    print_array(array, MAX_ELEMENTS);

    quick_sort(array, 0, MAX_ELEMENTS - 1);

    printf("\nSorted array:\n");
    print_array(array, MAX_ELEMENTS);

    return 0;
}