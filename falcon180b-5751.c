//Falcon-180B DATASET v1.0 Category: Memory management ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BLOCKS 100
#define BLOCK_SIZE 1024

typedef struct {
    char *data;
    int size;
} Block;

Block *free_list = (void*)0;
int num_free_blocks = 0;

void init() {
    free_list = (Block*)malloc(sizeof(Block) * MAX_BLOCKS);
    if (free_list == NULL) {
        printf("Error: Failed to allocate memory for free list.\n");
        exit(1);
    }
    memset(free_list, 0, sizeof(Block) * MAX_BLOCKS);
    num_free_blocks = MAX_BLOCKS;
}

void *my_malloc(int size) {
    Block *block;
    int i;

    if (free_list == NULL)
        init();

    for (i = 0; i < num_free_blocks; i++) {
        block = &free_list[i];
        if (block->size == size) {
            free_list[i] = free_list[--num_free_blocks];
            return (void*)(block->data);
        }
    }

    if (num_free_blocks >= MAX_BLOCKS) {
        printf("Error: No more memory available.\n");
        exit(1);
    }

    block = &free_list[num_free_blocks++];
    block->data = malloc(size + sizeof(int));
    if (block->data == NULL) {
        printf("Error: Failed to allocate memory.\n");
        exit(1);
    }
    block->size = size;
    return (void*)(block->data + sizeof(int));
}

void my_free(void *ptr) {
    if (ptr == NULL)
        return;

    Block *block = (Block*)((char*)ptr - sizeof(int));
    free(block->data);
    free_list[--num_free_blocks] = *block;
}

int main() {
    char *str1 = my_malloc(10);
    char *str2 = my_malloc(20);
    char *str3 = my_malloc(30);

    strcpy(str1, "Neo");
    strcpy(str2, "Trinity");
    strcpy(str3, "Morpheus");

    printf("Strings: %s, %s, %s\n", str1, str2, str3);

    my_free(str1);
    my_free(str2);
    my_free(str3);

    return 0;
}