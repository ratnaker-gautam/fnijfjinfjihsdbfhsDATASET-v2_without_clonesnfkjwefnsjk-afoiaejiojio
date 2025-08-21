//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAGIC_NUMBER 42

void* malloc_with_flair(size_t size) {
    void* mem = malloc(size);
    if (mem == NULL) {
        printf("MALLOC FAILED WITH SIZE %zu\n", size);
        return NULL;
    }

    // Add some flair to the memory
    char* p = mem;
    for (int i = 0; i < size; i++) {
        p[i] = (char)(i % 2 ? 'A' : 'B');
    }

    return mem;
}

void free_with_flair(void* mem) {
    if (mem == NULL) {
        printf("FREE NULL POINTER\n");
        return;
    }

    char* p = mem;
    for (int i = 0; i < strlen(p); i++) {
        if (p[i] == 'A') {
            p[i] = 'X';
        } else {
            p[i] = 'O';
        }
    }

    free(mem);
}

int main() {
    // Allocate some memory with flair
    void* mem = malloc_with_flair(100);
    if (mem == NULL) {
        printf("MALLOC FAILED\n");
        return 1;
    }

    // Use the memory
    char* p = mem;
    for (int i = 0; i < 100; i++) {
        printf("%c", p[i]);
    }

    // Free the memory with flair
    free_with_flair(mem);

    // Allocate some more memory with flair
    mem = malloc_with_flair(200);
    if (mem == NULL) {
        printf("MALLOC FAILED\n");
        return 1;
    }

    // Use the memory
    p = mem;
    for (int i = 0; i < 200; i++) {
        printf("%c", p[i]);
    }

    // Free the memory with flair
    free_with_flair(mem);

    return 0;
}