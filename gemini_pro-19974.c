//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    int len;
} array_t;

array_t *array_create(int len) {
    array_t *arr = malloc(sizeof(array_t));
    if (!arr) return NULL;
    arr->data = malloc(sizeof(int) * len);
    if (!arr->data) {
        free(arr);
        return NULL;
    }
    arr->len = len;
    return arr;
}

void array_destroy(array_t *arr) {
    if (!arr) return;
    free(arr->data);
    free(arr);
}

int array_get(array_t *arr, int idx) {
    if (!arr || idx < 0 || idx >= arr->len) return -1;
    return arr->data[idx];
}

int array_set(array_t *arr, int idx, int val) {
    if (!arr || idx < 0 || idx >= arr->len) return -1;
    arr->data[idx] = val;
    return 0;
}

int main() {
    array_t *arr = array_create(10);
    if (!arr) {
        fprintf(stderr, "Error: failed to allocate memory for array\n");
        return 1;
    }
    for (int i = 0; i < arr->len; i++) {
        array_set(arr, i, i * i);
    }
    for (int i = 0; i < arr->len; i++) {
        printf("%d ", array_get(arr, i));
    }
    printf("\n");
    array_destroy(arr);
    return 0;
}