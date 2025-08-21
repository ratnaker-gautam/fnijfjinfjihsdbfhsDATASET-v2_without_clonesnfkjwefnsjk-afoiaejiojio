//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define DEFAULT_SIZE 10

typedef struct {
    int *array;
    int size;
    int capacity;
} DynamicArray;

DynamicArray *create_array(int size) {
    DynamicArray *array = malloc(sizeof(DynamicArray));
    if (array == NULL) {
        return NULL;
    }

    array->size = 0;
    array->capacity = size;
    array->array = malloc(sizeof(int) * array->capacity);
    if (array->array == NULL) {
        free(array);
        return NULL;
    }

    return array;
}

void destroy_array(DynamicArray *array) {
    free(array->array);
    free(array);
}

int get_element(DynamicArray *array, int index) {
    if (index < 0 || index >= array->size) {
        return -1;
    }

    return array->array[index];
}

void set_element(DynamicArray *array, int index, int value) {
    if (index < 0 || index >= array->size) {
        return;
    }

    array->array[index] = value;
}

void add_element(DynamicArray *array, int value) {
    if (array->size >= array->capacity) {
        int new_capacity = array->capacity * 2;
        int *new_array = realloc(array->array, sizeof(int) * new_capacity);
        if (new_array == NULL) {
            return;
        }

        array->array = new_array;
        array->capacity = new_capacity;
    }

    array->array[array->size] = value;
    array->size++;
}

void remove_element(DynamicArray *array, int index) {
    if (index < 0 || index >= array->size) {
        return;
    }

    for (int i = index + 1; i < array->size; i++) {
        array->array[i - 1] = array->array[i];
    }

    array->size--;
}

void print_array(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->array[i]);
    }

    printf("\n");
}

int compare_arrays(DynamicArray *array1, DynamicArray *array2) {
    if (array1->size != array2->size) {
        return 1;
    }

    for (int i = 0; i < array1->size; i++) {
        if (array1->array[i] != array2->array[i]) {
            return 1;
        }
    }

    return 0;
}

int main() {
    DynamicArray *array1 = create_array(DEFAULT_SIZE);
    if (array1 == NULL) {
        return 1;
    }

    for (int i = 0; i < 10; i++) {
        add_element(array1, i);
    }

    print_array(array1);

    DynamicArray *array2 = create_array(DEFAULT_SIZE);
    if (array2 == NULL) {
        destroy_array(array1);
        return 1;
    }

    for (int i = 0; i < 10; i++) {
        add_element(array2, i);
    }

    if (compare_arrays(array1, array2) == 0) {
        printf("The arrays are equal.\n");
    } else {
        printf("The arrays are not equal.\n");
    }

    destroy_array(array1);
    destroy_array(array2);

    return 0;
}