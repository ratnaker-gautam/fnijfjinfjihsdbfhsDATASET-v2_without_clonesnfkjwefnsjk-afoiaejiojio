//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

// Define a custom memory management API
typedef struct MemoryManager {
    void *start;
    size_t size;
    void *current;
} MemoryManager;

// Initialize a memory manager
void init_memory_manager(MemoryManager *manager, void *start, size_t size) {
    manager->start = start;
    manager->size = size;
    manager->current = start;
}

// Allocate memory from the memory manager
void *malloc_custom(MemoryManager *manager, size_t size) {
    if (manager->current + size <= manager->start + manager->size) {
        void *ptr = manager->current;
        manager->current += size;
        return ptr;
    } else {
        return NULL;
    }
}

// Free memory from the memory manager
void free_custom(MemoryManager *manager, void *ptr) {
    if (ptr >= manager->start && ptr < manager->current) {
        manager->current = ptr;
    }
}

// Example usage
int main() {
    // Allocate a chunk of memory for the memory manager
    char memory_pool[1024];

    // Initialize the memory manager
    MemoryManager manager;
    init_memory_manager(&manager, memory_pool, sizeof(memory_pool));

    // Allocate some memory using the memory manager
    char *str1 = malloc_custom(&manager, 100);
    char *str2 = malloc_custom(&manager, 200);
    char *str3 = malloc_custom(&manager, 300);

    // Use the allocated memory
    strcpy(str1, "Hello");
    strcpy(str2, "World");
    strcpy(str3, "!");

    // Free some memory using the memory manager
    free_custom(&manager, str2);

    // Reallocate the freed memory
    char *str4 = malloc_custom(&manager, 150);

    // Use the reallocated memory
    strcpy(str4, "Reallocated");

    // Print the results
    printf("%s %s %s %s\n", str1, str2, str3, str4);

    // Free all memory
    free_custom(&manager, str1);
    free_custom(&manager, str3);
    free_custom(&manager, str4);

    return 0;
}