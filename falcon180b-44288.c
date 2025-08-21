//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int capacity;
    int size;
} Vector;

Vector *vector_create(int capacity) {
    Vector *v = (Vector *)malloc(sizeof(Vector));
    v->data = (int *)malloc(capacity * sizeof(int));
    v->capacity = capacity;
    v->size = 0;
    return v;
}

void vector_destroy(Vector *v) {
    free(v->data);
    free(v);
}

void vector_push(Vector *v, int value) {
    if (v->size == v->capacity) {
        v->capacity *= 2;
        v->data = (int *)realloc(v->data, v->capacity * sizeof(int));
    }
    v->data[v->size++] = value;
}

int vector_pop(Vector *v) {
    if (v->size == 0) {
        return -1;
    }
    return v->data[--v->size];
}

int vector_peek(Vector *v, int index) {
    if (index < 0 || index >= v->size) {
        return -1;
    }
    return v->data[index];
}

int vector_size(Vector *v) {
    return v->size;
}

int main() {
    int capacity = 10;
    Vector *v = vector_create(capacity);

    srand(time(NULL));
    for (int i = 0; i < 100000; i++) {
        int action = rand() % 3;
        switch (action) {
            case 0:
                int value = rand() % 100;
                vector_push(v, value);
                printf("Pushed value %d\n", value);
                break;
            case 1:
                int index = rand() % v->size;
                int peeked_value = vector_peek(v, index);
                printf("Peeked value at index %d: %d\n", index, peeked_value);
                break;
            case 2:
                int popped_value = vector_pop(v);
                printf("Popped value: %d\n", popped_value);
                break;
        }
    }

    vector_destroy(v);
    return 0;
}