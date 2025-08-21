//MISTRAL-7B DATASET v1.0 Category: RAM usage monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RAM_SIZE 1024 * 1024
#define HEAP_SIZE 128
#define BUF_SIZE 64

typedef struct {
    char name[BUF_SIZE];
    size_t size;
    int freed;
} heap_t;

heap_t heap[HEAP_SIZE];
size_t total_allocated = 0;
size_t total_free = RAM_SIZE;

void *my_malloc(size_t size) {
    for (int i = 0; i < HEAP_SIZE; i++) {
        if (!heap[i].freed && total_free >= size) {
            strcpy(heap[i].name, "Unknown");
            heap[i].size = size;
            heap[i].freed = 0;
            total_free -= size;
            return (void*) (&heap[i] + sizeof(heap_t));
        }
        if (total_free < size && i < HEAP_SIZE - 1) {
            continue;
        }
        void *ptr = malloc(size);
        if (!ptr) {
            return NULL;
        }
        total_allocated += size;
        strcpy(heap[HEAP_SIZE - 1].name, "System");
        heap[HEAP_SIZE - 1].size = size;
        heap[HEAP_SIZE - 1].freed = 0;
        return ptr;
    }

    void *ptr = malloc(size);
    if (!ptr) {
        return NULL;
    }
    total_allocated += size;
    strcpy(heap[HEAP_SIZE].name, "System");
    heap[HEAP_SIZE].size = size;
    heap[HEAP_SIZE].freed = 0;
    return ptr;
}

void my_free(void *ptr) {
    if (ptr <= (void*) heap || (char*) ptr >= (char*) &heap[HEAP_SIZE]) {
        return;
    }

    for (int i = 0; i < HEAP_SIZE; i++) {
        if ((char*) heap[i].name <= (char*) ptr && (char*) heap[i].name + BUF_SIZE > (char*) ptr) {
            total_free += heap[i].size;
            heap[i].freed = 1;
            break;
        }
    }

    free(ptr);
    total_allocated -= heap[HEAP_SIZE - 1].size;
}

void print_heap() {
    printf("Heap statistics:\n");
    printf("Total allocated: %ld bytes\n", total_allocated);
    printf("Total free: %ld bytes\n", total_free);
    printf("Used: %ld bytes\n", total_allocated - total_free);

    for (int i = 0; i < HEAP_SIZE; i++) {
        if (heap[i].freed) {
            continue;
        }
        printf("%s: %ld bytes\n", heap[i].name, heap[i].size);
    }
}

int main() {
    int *a = my_malloc(sizeof(int));
    int *b = my_malloc(sizeof(int) * 100);
    my_free(a);

    print_heap();

    return 0;
}