//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: protected
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_SIZE 1024

typedef struct {
    uint8_t data[MAX_SIZE];
    size_t size;
} my_vector_t;

void my_vector_init(my_vector_t* vec) {
    vec->size = 0;
}

void my_vector_push(my_vector_t* vec, uint8_t value) {
    if (vec->size == MAX_SIZE) {
        assert(0 && "Vector is full");
    }
    vec->data[vec->size] = value;
    vec->size++;
}

void my_vector_pop(my_vector_t* vec) {
    if (vec->size == 0) {
        assert(0 && "Vector is empty");
    }
    vec->size--;
}

void my_vector_clear(my_vector_t* vec) {
    vec->size = 0;
}

void my_vector_print(const my_vector_t* vec) {
    for (size_t i = 0; i < vec->size; i++) {
        printf("%hhu ", vec->data[i]);
    }
    printf("\n");
}

void my_vector_copy(const my_vector_t* src, my_vector_t* dest) {
    if (src->size > MAX_SIZE) {
        assert(0 && "Source vector is too large");
    }
    memcpy(dest->data, src->data, src->size);
    dest->size = src->size;
}

void my_vector_reverse(my_vector_t* vec) {
    size_t i = 0;
    size_t j = vec->size - 1;
    while (i < j) {
        uint8_t tmp = vec->data[i];
        vec->data[i] = vec->data[j];
        vec->data[j] = tmp;
        i++;
        j--;
    }
}

int main() {
    my_vector_t vec;
    my_vector_init(&vec);

    for (size_t i = 0; i < 1024; i++) {
        my_vector_push(&vec, i);
    }

    my_vector_print(&vec);

    my_vector_pop(&vec);

    my_vector_clear(&vec);

    my_vector_t vec2;
    my_vector_init(&vec2);

    my_vector_copy(&vec, &vec2);

    my_vector_reverse(&vec);

    my_vector_print(&vec);
    my_vector_print(&vec2);

    return 0;
}