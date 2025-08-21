//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BLOCKS 1000

typedef struct {
    void *ptr;
    size_t size;
} block_t;

block_t blocks[MAX_BLOCKS];
int num_blocks = 0;

void *xmalloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Error: Out of memory.\n");
        exit(1);
    }

    blocks[num_blocks].ptr = ptr;
    blocks[num_blocks].size = size;
    num_blocks++;

    return ptr;
}

void xfree(void *ptr) {
    int i;

    for (i = 0; i < num_blocks; i++) {
        if (blocks[i].ptr == ptr) {
            free(ptr);
            blocks[i] = blocks[num_blocks - 1];
            num_blocks--;
            break;
        }
    }
}

void print_ram_usage() {
    size_t total_size = 0;
    int i;

    for (i = 0; i < num_blocks; i++) {
        total_size += blocks[i].size;
    }

    printf("RAM usage: %lu bytes\n", total_size);
}

int main() {
    int *array = xmalloc(sizeof(int) * 1000);
    memset(array, 0, sizeof(int) * 1000);

    print_ram_usage();

    xfree(array);

    print_ram_usage();

    return 0;
}