//Gemma-7B DATASET v1.0 Category: Memory management ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define MAX_ALLOCATIONS 10

typedef struct MemoryBlock {
    struct MemoryBlock* next;
    void* data;
    int size;
} MemoryBlock;

MemoryBlock* head = NULL;

void* allocate(int size) {
    if (head == NULL) {
        head = (MemoryBlock*)malloc(sizeof(MemoryBlock));
        head->next = NULL;
        head->data = (void*)malloc(size);
        head->size = size;
    } else {
        MemoryBlock* current = head;
        while (current->next) {
            current = current->next;
        }
        current->next = (MemoryBlock*)malloc(sizeof(MemoryBlock));
        current->next->next = NULL;
        current->next->data = (void*)malloc(size);
        current->next->size = size;
    }
    return head->data;
}

void free(void* ptr) {
    MemoryBlock* current = head;
    MemoryBlock* previous = NULL;
    while (current) {
        if (current->data == ptr) {
            if (previous) {
                previous->next = current->next;
            } else {
                head = current->next;
            }
            free(current->data);
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
    printf("Error: Pointer not found.\n");
}

int main() {
    allocate(10);
    allocate(20);
    allocate(30);
    allocate(40);
    allocate(50);
    allocate(60);
    allocate(70);
    allocate(80);
    allocate(90);
    allocate(100);

    free(allocate(10));
    free(allocate(20));
    free(allocate(30));

    return 0;
}