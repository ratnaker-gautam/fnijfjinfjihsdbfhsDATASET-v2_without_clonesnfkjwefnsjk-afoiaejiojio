//Gemma-7B DATASET v1.0 Category: Memory management ; Style: post-apocalyptic
#include <stdlib.h>
#include <stdio.h>

#define MAX_MEMORY 1024

typedef struct MemoryCell {
    void* data;
    struct MemoryCell* next;
} MemoryCell;

MemoryCell* head = NULL;

void* allocate(int size) {
    MemoryCell* newCell = malloc(sizeof(MemoryCell) + size);
    if (newCell == NULL) {
        return NULL;
    }
    newCell->data = (void*) ((char*) newCell + sizeof(MemoryCell));
    newCell->next = head;
    head = newCell;
    return newCell->data;
}

void free(void* ptr) {
    MemoryCell* current = head;
    MemoryCell* previous = NULL;
    while (current) {
        if (ptr == current->data) {
            if (previous) {
                previous->next = current->next;
            } else {
                head = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
    return;
}

int main() {
    allocate(10);
    allocate(20);
    allocate(30);
    free(allocate(40));
    free(allocate(50));

    return 0;
}