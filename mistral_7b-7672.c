//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

typedef struct Block {
    size_t size;
    void* data;
    struct Block* next;
} Block;

Block* head = NULL;

void init_memory_manager() {
    head = NULL;
}

void* allocate(size_t size) {
    Block* new_block = (Block*)calloc(1, sizeof(Block) + size);
    if (new_block == NULL) {
        return NULL;
    }
    new_block->size = size;
    new_block->next = head;
    head = new_block;
    return (void*)(new_block + 1);
}

void deallocate(void* ptr) {
    Block* current = head;
    Block* previous = NULL;

    while (current != NULL) {
        if (current + sizeof(Block) == ptr) {
            if (previous == NULL) {
                head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            break;
        }
        previous = current;
        current = current->next;
    }
}

void print_memory() {
    Block* current = head;

    while (current != NULL) {
        printf("Block at address %p: Size = %d\n", current, current->size);
        current = current->next;
    }
}

int main() {
    init_memory_manager();
    int* a = (int*)allocate(sizeof(int));
    int* b = (int*)allocate(sizeof(int) * 10);
    int* c = (int*)allocate(sizeof(int) * 20);

    print_memory();

    deallocate(a);
    deallocate(b);
    deallocate(c);

    print_memory();

    return 0;
}