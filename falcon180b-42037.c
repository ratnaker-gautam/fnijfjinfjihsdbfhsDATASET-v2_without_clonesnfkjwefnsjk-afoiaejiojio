//Falcon-180B DATASET v1.0 Category: Memory management ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMORY_ALLOCATIONS 10

typedef struct {
    void* address;
    size_t size;
    char* file;
    int line;
} MemoryAllocation;

MemoryAllocation memoryAllocations[MAX_MEMORY_ALLOCATIONS];
int numMemoryAllocations = 0;

void* malloc(size_t size) {
    void* result = malloc(size);
    if (result!= NULL) {
        if (numMemoryAllocations >= MAX_MEMORY_ALLOCATIONS) {
            printf("Sorry, I can't remember where I put my keys.\n");
            exit(1);
        }
        memoryAllocations[numMemoryAllocations].address = result;
        memoryAllocations[numMemoryAllocations].size = size;
        memoryAllocations[numMemoryAllocations].file = __FILE__;
        memoryAllocations[numMemoryAllocations].line = __LINE__;
        numMemoryAllocations++;
    }
    return result;
}

void* calloc(size_t count, size_t size) {
    void* result = calloc(count, size);
    if (result!= NULL) {
        if (numMemoryAllocations >= MAX_MEMORY_ALLOCATIONS) {
            printf("Sorry, I can't remember where I put my keys.\n");
            exit(1);
        }
        memoryAllocations[numMemoryAllocations].address = result;
        memoryAllocations[numMemoryAllocations].size = count * size;
        memoryAllocations[numMemoryAllocations].file = __FILE__;
        memoryAllocations[numMemoryAllocations].line = __LINE__;
        numMemoryAllocations++;
    }
    return result;
}

void* realloc(void* ptr, size_t size) {
    void* result = realloc(ptr, size);
    if (result!= NULL) {
        int i;
        for (i = 0; i < numMemoryAllocations; i++) {
            if (memoryAllocations[i].address == ptr) {
                memoryAllocations[i].size = size;
                break;
            }
        }
        if (i == numMemoryAllocations) {
            printf("Sorry, I can't remember where I put my keys.\n");
            exit(1);
        }
    }
    return result;
}

void free(void* ptr) {
    int i;
    for (i = 0; i < numMemoryAllocations; i++) {
        if (memoryAllocations[i].address == ptr) {
            free(ptr);
            numMemoryAllocations--;
            break;
        }
    }
    if (i == numMemoryAllocations) {
        printf("Sorry, I can't remember where I put my keys.\n");
        exit(1);
    }
}

void printMemoryAllocations() {
    int i;
    for (i = 0; i < numMemoryAllocations; i++) {
        printf("Allocation %d:\n", i);
        printf("  Address: %p\n", memoryAllocations[i].address);
        printf("  Size: %zu bytes\n", memoryAllocations[i].size);
        printf("  File: %s\n", memoryAllocations[i].file);
        printf("  Line: %d\n", memoryAllocations[i].line);
        printf("\n");
    }
}

int main() {
    int i;
    for (i = 0; i < 100; i++) {
        char* str = malloc(10);
        sprintf(str, "Hello, world! ");
        printf("%s\n", str);
        free(str);
    }
    printMemoryAllocations();
    return 0;
}