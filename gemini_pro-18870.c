//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MALLOC_CONFIG CONFIG_MALLOC_ARENA

#if MALLOC_CONFIG == CONFIG_MALLOC_ARENA
#define ARENA_SIZE (1024 * 1024)
static char arena_buffer[ARENA_SIZE];

void *malloc(size_t size) {
    static char *arena_ptr = arena_buffer;
    if (arena_ptr + size <= arena_buffer + ARENA_SIZE) {
        void *ptr = arena_ptr;
        arena_ptr += size;
        return ptr;
    }
    return NULL;
}

void free(void *ptr) {
    // Do nothing
}
#elif MALLOC_CONFIG == CONFIG_MALLOC_SYSTEM
#include <malloc.h>

void *malloc(size_t size) {
    return _malloc(size);
}

void free(void *ptr) {
    _free(ptr);
}
#else
#error "Invalid malloc configuration"
#endif

int main() {
    char *str = malloc(100);
    if (str == NULL) {
        printf("Error: Out of memory\n");
        return 1;
    }

    strcpy(str, "Hello, world!");
    printf("%s\n", str);

    free(str);

    return 0;
}