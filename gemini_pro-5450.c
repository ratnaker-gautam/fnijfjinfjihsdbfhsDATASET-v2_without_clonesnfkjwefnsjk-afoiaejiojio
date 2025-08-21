//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PARANOID 1

typedef struct {
    int *data;
    int size;
} paranoid_array;

paranoid_array *paranoid_array_new(int size) {
    paranoid_array *array = malloc(sizeof(paranoid_array));
    if (array == NULL) {
        return NULL;
    }
    array->data = malloc(size * sizeof(int));
    if (array->data == NULL) {
        free(array);
        return NULL;
    }
    array->size = size;
    return array;
}

int paranoid_array_get(paranoid_array *array, int index) {
    if (index < 0 || index >= array->size) {
        fprintf(stderr, "paranoid_array_get: index out of bounds\n");
        exit(1);
    }
    return array->data[index];
}

void paranoid_array_set(paranoid_array *array, int index, int value) {
    if (index < 0 || index >= array->size) {
        fprintf(stderr, "paranoid_array_set: index out of bounds\n");
        exit(1);
    }
    array->data[index] = value;
}

void paranoid_array_free(paranoid_array *array) {
    if (array == NULL) {
        return;
    }
    if (array->data != NULL) {
        free(array->data);
    }
    free(array);
}

int main() {
    paranoid_array *array = paranoid_array_new(10);
    if (array == NULL) {
        fprintf(stderr, "paranoid_array_new: failed to allocate memory\n");
        exit(1);
    }
    for (int i = 0; i < array->size; i++) {
        paranoid_array_set(array, i, i * i);
    }
    for (int i = 0; i < array->size; i++) {
        printf("%d\n", paranoid_array_get(array, i));
    }
    paranoid_array_free(array);
    return 0;
}