//Gemma-7B DATASET v1.0 Category: Memory management ; Style: imaginative
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_MEMORY 1024

typedef struct MemoryCell {
    struct MemoryCell* next;
    char data[MAX_MEMORY];
} MemoryCell;

MemoryCell* head = NULL;

void* allocate(int size) {
    MemoryCell* newCell = (MemoryCell*)malloc(sizeof(MemoryCell) + size);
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

    return NULL;
}

int main() {
    allocate(10);
    allocate(20);
    allocate(30);

    free(allocate(10));
    free(allocate(20));

    return 0;
}