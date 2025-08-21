//Falcon-180B DATASET v1.0 Category: Memory management ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define HEAP_SIZE 1000

typedef struct {
    void* ptr;
    size_t size;
    int free;
} block_t;

block_t heap[HEAP_SIZE];
int top = -1;

void init() {
    for (int i = 0; i < HEAP_SIZE; i++) {
        heap[i].ptr = NULL;
        heap[i].size = 0;
        heap[i].free = 1;
    }
}

void* malloc(size_t size) {
    if (top == -1) {
        init();
    }

    int i = top;
    while ((heap[i].size < size) || (heap[i].free == 0)) {
        i--;
        if (i == -1) {
            printf("Out of memory!\n");
            exit(1);
        }
    }

    heap[i].free = 0;
    heap[i].size = size;
    void* ptr = heap[i].ptr;
    heap[i].ptr = (char*)ptr + size;
    return ptr;
}

void free(void* ptr) {
    if (ptr == NULL) {
        return;
    }

    int i = 0;
    while ((heap[i].ptr!= ptr) && (i < HEAP_SIZE)) {
        i++;
    }

    if (i == HEAP_SIZE) {
        printf("Invalid pointer!\n");
        exit(1);
    }

    heap[i].free = 1;
    heap[i].size = 0;
    heap[i].ptr = ptr;
}

int main() {
    char* str1 = (char*)malloc(10);
    strcpy(str1, "hello");
    printf("%s\n", str1);

    char* str2 = (char*)malloc(20);
    strcpy(str2, "world");
    printf("%s\n", str2);

    free(str1);
    free(str2);

    return 0;
}