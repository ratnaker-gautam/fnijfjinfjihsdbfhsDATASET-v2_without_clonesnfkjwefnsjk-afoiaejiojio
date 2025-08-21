//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARRAY_SIZE 100
#define MAGIC_NUMBER 52

struct noble_sort {
    int *array;
    int size;
};

void sort_noble_ascending(struct noble_sort *noble) {
    int i, j, temp;

    for (i = 0; i < noble->size - 1; i++) {
        for (j = i + 1; j < noble->size; j++) {
            if (noble->array[i] > noble->array[j]) {
                temp = noble->array[i];
                noble->array[i] = noble->array[j];
                noble->array[j] = temp;
            }
        }
    }
}

void sort_noble_descending(struct noble_sort *noble) {
    int i, j, temp;

    for (i = 0; i < noble->size - 1; i++) {
        for (j = i + 1; j < noble->size; j++) {
            if (noble->array[i] < noble->array[j]) {
                temp = noble->array[i];
                noble->array[i] = noble->array[j];
                noble->array[j] = temp;
            }
        }
    }
}

int main() {
    int noble_array[MAX_ARRAY_SIZE];
    struct noble_sort noble;

    // Initialize the noble array with random values
    for (int i = 0; i < MAX_ARRAY_SIZE; i++) {
        noble_array[i] = (int) (rand() % MAGIC_NUMBER) + 1;
    }

    // Print the initial array
    for (int i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("%d ", noble_array[i]);
    }
    printf("\n");

    // Sort the noble array ascending
    sort_noble_ascending(&noble);

    // Print the sorted array
    for (int i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("%d ", noble_array[i]);
    }
    printf("\n");

    // Sort the noble array descending
    sort_noble_descending(&noble);

    // Print the sorted array
    for (int i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("%d ", noble_array[i]);
    }
    printf("\n");

    return 0;
}