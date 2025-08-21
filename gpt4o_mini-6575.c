//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100
#define INITIAL_POOL_SIZE 5

typedef struct {
    char **strings;
    size_t size;
    size_t capacity;
} StringPool;

// Function prototypes
StringPool* create_pool(size_t capacity);
void destroy_pool(StringPool *pool);
int add_string(StringPool *pool, const char *str);
void print_pool(const StringPool *pool);
void free_string(StringPool *pool, size_t index);
void handle_memory_error();

int main() {
    StringPool *pool = create_pool(INITIAL_POOL_SIZE);
    
    if (pool == NULL) {
        handle_memory_error();
        return EXIT_FAILURE;
    }

    add_string(pool, "Hello, world!");
    add_string(pool, "Memory management in C.");
    add_string(pool, "Secure coding practices.");
    
    print_pool(pool);
    
    free_string(pool, 1); // Free the second string
    print_pool(pool);
    
    destroy_pool(pool);
    
    return EXIT_SUCCESS;
}

StringPool* create_pool(size_t capacity) {
    StringPool *pool = (StringPool *)malloc(sizeof(StringPool));
    if (pool == NULL) {
        return NULL;
    }

    pool->strings = (char **)malloc(capacity * sizeof(char *));
    if (pool->strings == NULL) {
        free(pool);
        return NULL;
    }

    pool->size = 0;
    pool->capacity = capacity;

    return pool;
}

void destroy_pool(StringPool *pool) {
    if (pool) {
        for (size_t i = 0; i < pool->size; i++) {
            free(pool->strings[i]);
        }
        free(pool->strings);
        free(pool);
    }
}

int add_string(StringPool *pool, const char *str) {
    if (pool->size >= pool->capacity) {
        size_t new_capacity = pool->capacity * 2;
        char **new_strings = (char **)realloc(pool->strings, new_capacity * sizeof(char *));

        if (new_strings == NULL) {
            return -1; // Failed to reallocate
        }
        
        pool->strings = new_strings;
        pool->capacity = new_capacity;
    }

    pool->strings[pool->size] = (char *)malloc((strlen(str) + 1) * sizeof(char));
    if (pool->strings[pool->size] == NULL) {
        return -1; // Failed to allocate string
    }

    strcpy(pool->strings[pool->size], str);
    pool->size++;
    
    return 0; // Success
}

void print_pool(const StringPool *pool) {
    printf("String Pool (%zu strings):\n", pool->size);
    for (size_t i = 0; i < pool->size; i++) {
        printf("[%zu]: %s\n", i, pool->strings[i]);
    }
    printf("\n");
}

void free_string(StringPool *pool, size_t index) {
    if (index < pool->size) {
        free(pool->strings[index]);
        pool->strings[index] = NULL;

        // Shift remaining strings down
        for (size_t i = index; i < pool->size - 1; i++) {
            pool->strings[i] = pool->strings[i + 1];
        }
        pool->strings[pool->size - 1] = NULL;
        pool->size--;
    } else {
        printf("Index out of bounds: %zu\n", index);
    }
}

void handle_memory_error() {
    fprintf(stderr, "Memory allocation failed!\n");
}