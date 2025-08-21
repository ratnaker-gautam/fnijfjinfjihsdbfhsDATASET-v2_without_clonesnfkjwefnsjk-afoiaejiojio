//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 100000

typedef struct {
    int value;
    int index;
} element;

element arr[SIZE];

void swap(element *a, element *b) {
    element temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void selection_sort(element *arr, int size) {
    int i, j, min_idx;
    for (i = 0; i < size - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < size; j++) {
            if (arr[j].value < arr[min_idx].value) {
                min_idx = j;
            }
        }
        swap(&arr[min_idx], &arr[i]);
    }
}

void generate_random_data(element *arr) {
    int i;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        arr[i].value = rand() % 100;
        arr[i].index = i;
    }
}

int main() {
    int i;
    clock_t start, end;

    generate_random_data(arr);

    start = clock();
    selection_sort(arr, SIZE);
    end = clock();

    printf("Sorted Array in Ascending Order:\n");
    for (i = 0; i < SIZE; i++) {
        printf("Element %d: %d\n", arr[i].index, arr[i].value);
    }

    printf("\nTime taken by selection sort: %f seconds\n",
           (float) (end - start) / CLOCKS_PER_SEC);

    return 0;
}