//Falcon-180B DATASET v1.0 Category: Memory management ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ALLOC 1000

typedef struct {
    int *memory;
    int size;
    int capacity;
} Memory;

void init(Memory *m) {
    m->memory = (int *)malloc(MAX_ALLOC * sizeof(int));
    m->size = 0;
    m->capacity = MAX_ALLOC;
}

void destroy(Memory *m) {
    free(m->memory);
    m->size = 0;
    m->capacity = 0;
}

void resize(Memory *m) {
    m->capacity *= 2;
    m->memory = (int *)realloc(m->memory, m->capacity * sizeof(int));
}

int allocate(Memory *m, int n) {
    if (m->size + n > m->capacity) {
        resize(m);
    }
    int *ptr = m->memory + m->size;
    m->size += n;
    return ptr - m->memory;
}

void deallocate(Memory *m, int index, int n) {
    if (index + n > m->size) {
        printf("Invalid deallocation\n");
        return;
    }
    m->size -= n;
}

int main() {
    Memory m;
    init(&m);
    int *ptr1 = allocate(&m, 10);
    int *ptr2 = allocate(&m, 20);
    int *ptr3 = allocate(&m, 30);
    int *ptr4 = allocate(&m, 40);
    printf("Allocated memory: %d %d %d %d\n", ptr1 - m.memory, ptr2 - m.memory, ptr3 - m.memory, ptr4 - m.memory);
    deallocate(&m, ptr3 - m.memory, 30);
    deallocate(&m, ptr1 - m.memory, 10);
    printf("Deallocated memory: %d %d\n", ptr1 - m.memory, ptr3 - m.memory);
    destroy(&m);
    return 0;
}