//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Our cheerful memory manager
typedef struct memory_manager {
    void *memory;   // The big block of memory we're managing
    size_t size;    // How big it is
    size_t used;    // How much of it is in use
} memory_manager;

// Create a new memory manager
memory_manager* create_memory_manager(size_t size) {
    memory_manager *manager = malloc(sizeof(memory_manager));
    if (!manager) {
        printf("Oops, not enough memory to create memory manager!\n");
        return NULL;
    }
    manager->memory = malloc(size);
    if (!manager->memory) {
        printf("Oops, not enough memory to allocate memory!\n");
        free(manager);
        return NULL;
    }
    manager->size = size;
    manager->used = 0;
    return manager;
}

// Destroy a memory manager
void destroy_memory_manager(memory_manager *manager) {
    free(manager->memory);
    free(manager);
}

// Allocate some memory from the manager
void* allocate_memory(memory_manager *manager, size_t size) {
    if (manager->used + size > manager->size) {
        printf("Oops, not enough memory to allocate!\n");
        return NULL;
    }
    void *memory = manager->memory + manager->used;
    manager->used += size;
    return memory;
}

// Free some memory back to the manager
void free_memory(memory_manager *manager, void *memory) {
    if (memory < manager->memory || memory >= manager->memory + manager->size) {
        printf("Oops, trying to free memory that wasn't allocated!\n");
        return;
    }
    size_t offset = memory - manager->memory;
    if (offset + 1 < manager->used) {
        // Shift the remaining memory down to fill the hole
        memmove(memory, memory + 1, manager->used - offset - 1);
    }
    manager->used--;
}

// Print the status of the memory manager
void print_memory_manager(memory_manager *manager) {
    printf("Memory manager status:\n");
    printf("Size: %zu bytes\n", manager->size);
    printf("Used: %zu bytes\n", manager->used);
    printf("Free: %zu bytes\n", manager->size - manager->used);
}

// Our cheerful main function
int main() {
    // Create a memory manager with 1024 bytes of memory
    memory_manager *manager = create_memory_manager(1024);
    if (!manager) {
        return 1;
    }

    // Allocate some memory and print a cheerful message
    char *message = allocate_memory(manager, 50);
    if (!message) {
        return 1;
    }
    strcpy(message, "Hello, world!\n");
    printf("%s", message);

    // Free the memory and print another cheerful message
    free_memory(manager, message);
    printf("Memory freed!\n");

    // Print the status of the memory manager
    print_memory_manager(manager);

    // Destroy the memory manager and print a final cheerful message
    destroy_memory_manager(manager);
    printf("Memory manager destroyed!\n");

    return 0;
}