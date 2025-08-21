//Falcon-180B DATASET v1.0 Category: Memory management ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define a struct for our memory block
typedef struct {
    void* data;
    size_t size;
    bool is_allocated;
} memory_block_t;

// Initialize our heap with a fixed size
#define HEAP_SIZE 1000000
static memory_block_t heap[HEAP_SIZE];

// Initialize our heap
void init_heap() {
    for (int i = 0; i < HEAP_SIZE; ++i) {
        heap[i].data = NULL;
        heap[i].size = 0;
        heap[i].is_allocated = false;
    }
}

// Our custom malloc function
void* my_malloc(size_t size) {
    // Search for a free block of memory that is large enough
    for (int i = 0; i < HEAP_SIZE; ++i) {
        if (!heap[i].is_allocated && heap[i].size >= size) {
            // Found a suitable block, mark it as allocated
            heap[i].is_allocated = true;
            return heap[i].data;
        }
    }

    // No suitable block found, return NULL
    return NULL;
}

// Our custom free function
void my_free(void* ptr) {
    // Search for the block containing the given pointer
    for (int i = 0; i < HEAP_SIZE; ++i) {
        if (heap[i].is_allocated && heap[i].data == ptr) {
            // Found the block, mark it as free
            heap[i].is_allocated = false;
            break;
        }
    }
}

int main() {
    init_heap();

    // Allocate some memory
    void* ptr1 = my_malloc(100);
    void* ptr2 = my_malloc(200);

    // Use the allocated memory
    char* str1 = ptr1;
    strcpy(str1, "Hello, world!");

    int* arr2 = ptr2;
    for (int i = 0; i < 200 / sizeof(int); ++i) {
        arr2[i] = i;
    }

    // Free the allocated memory
    my_free(ptr1);
    my_free(ptr2);

    return 0;
}