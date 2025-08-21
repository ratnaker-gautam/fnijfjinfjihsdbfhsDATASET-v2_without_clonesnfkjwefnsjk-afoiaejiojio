//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

struct _ptr {
    void *ptr;
    struct _ptr *next;
};

struct _ptr **allocated;

void *malloc(size_t size) {
    struct _ptr *new_ptr = malloc(sizeof(struct _ptr));
    new_ptr->ptr = malloc(size);
    new_ptr->next = *allocated;
    *allocated = new_ptr;
    return new_ptr->ptr;
}

void free(void *ptr) {
    struct _ptr *current = *allocated;
    struct _ptr *previous = NULL;
    while (current != NULL) {
        if (current->ptr == ptr) {
            free(current->ptr);
            if (previous == NULL) {
                *allocated = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}

int main() {
    allocated = malloc(sizeof(struct _ptr *));
    *allocated = NULL;

    int *ptr = malloc(sizeof(int));
    *ptr = 42;

    printf("%d\n", *ptr);

    free(ptr);

    return 0;
}