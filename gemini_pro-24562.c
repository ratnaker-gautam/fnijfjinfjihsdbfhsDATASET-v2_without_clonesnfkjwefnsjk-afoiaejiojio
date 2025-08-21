//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *arr;
    int size;
} int_array;

int_array *create_int_array(int size) {
    int_array *array = malloc(sizeof(int_array));
    if (!array) {
        return NULL;
    }

    array->arr = malloc(sizeof(int) * size);
    if (!array->arr) {
        free(array);
        return NULL;
    }

    array->size = size;

    return array;
}

void free_int_array(int_array *array) {
    if (!array) {
        return;
    }

    if (array->arr) {
        free(array->arr);
    }

    free(array);
}

int main() {
    int_array *array = create_int_array(10);
    if (!array) {
        printf("Error: Could not allocate memory for array.\n");
        return 1;
    }

    // Initialize the array with some values
    for (int i = 0; i < array->size; i++) {
        array->arr[i] = i * i;
    }

    // Print the array
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->arr[i]);
    }
    printf("\n");

    // Free the array
    free_int_array(array);

    return 0;
}