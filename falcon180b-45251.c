//Falcon-180B DATASET v1.0 Category: Memory management ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

typedef struct {
    int *data;
    int size;
    int capacity;
} Vector;

void vector_init(Vector *vec) {
    vec->data = malloc(SIZE * sizeof(int));
    if (vec->data == NULL) {
        printf("Error: Memory allocation failed!\n");
        exit(1);
    }
    vec->size = 0;
    vec->capacity = SIZE;
}

void vector_push_back(Vector *vec, int value) {
    if (vec->size == vec->capacity) {
        vec->capacity *= 2;
        vec->data = realloc(vec->data, vec->capacity * sizeof(int));
        if (vec->data == NULL) {
            printf("Error: Memory allocation failed!\n");
            exit(1);
        }
    }
    vec->data[vec->size++] = value;
}

void vector_print(Vector *vec) {
    printf("[");
    for (int i = 0; i < vec->size; i++) {
        printf("%d", vec->data[i]);
        if (i!= vec->size - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

void vector_destroy(Vector *vec) {
    free(vec->data);
}

int main() {
    Vector vec;
    vector_init(&vec);

    vector_push_back(&vec, 1);
    vector_push_back(&vec, 2);
    vector_push_back(&vec, 3);

    vector_print(&vec);

    vector_destroy(&vec);

    return 0;
}