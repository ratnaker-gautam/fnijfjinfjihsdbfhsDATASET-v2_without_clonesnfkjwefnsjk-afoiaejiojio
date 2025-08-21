//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512
#define MAX_BLOCKS 1024

typedef struct {
    char name[32];
    int size;
    int start_block;
} file_t;

typedef struct {
    char data[BLOCK_SIZE];
    int next_block;
} block_t;

file_t files[MAX_BLOCKS];
block_t blocks[MAX_BLOCKS];
int free_blocks[MAX_BLOCKS];
int num_free_blocks = MAX_BLOCKS;

void init_filesystem() {
    for (int i = 0; i < MAX_BLOCKS; i++) {
        free_blocks[i] = i;
    }
}

int create_file(char *name, int size) {
    if (size > MAX_BLOCKS) {
        printf("Error: File size too large.\n");
        return -1;
    }

    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (strcmp(files[i].name, "") == 0) {
            strcpy(files[i].name, name);
            files[i].size = size;
            files[i].start_block = -1;
            return i;
        }
    }

    printf("Error: No free inodes.\n");
    return -1;
}

int allocate_block() {
    if (num_free_blocks == 0) {
        printf("Error: No free blocks.\n");
        return -1;
    }

    int block = free_blocks[num_free_blocks - 1];
    num_free_blocks--;
    return block;
}

void free_block(int block) {
    free_blocks[num_free_blocks] = block;
    num_free_blocks++;
}

int write_block(int file, int block, char *data) {
    if (file < 0 || file >= MAX_BLOCKS) {
        printf("Error: Invalid file descriptor.\n");
        return -1;
    }

    if (block < 0 || block >= MAX_BLOCKS) {
        printf("Error: Invalid block number.\n");
        return -1;
    }

    if (block >= files[file].size) {
        printf("Error: Writing beyond end of file.\n");
        return -1;
    }

    strcpy(blocks[block].data, data);
    return 0;
}

int read_block(int file, int block, char *data) {
    if (file < 0 || file >= MAX_BLOCKS) {
        printf("Error: Invalid file descriptor.\n");
        return -1;
    }

    if (block < 0 || block >= MAX_BLOCKS) {
        printf("Error: Invalid block number.\n");
        return -1;
    }

    if (block >= files[file].size) {
        printf("Error: Reading beyond end of file.\n");
        return -1;
    }

    strcpy(data, blocks[block].data);
    return 0;
}

int main() {
    init_filesystem();

    int file = create_file("hello.txt", 3);
    if (file < 0) {
        return 1;
    }

    int block = allocate_block();
    if (block < 0) {
        return 1;
    }

    write_block(file, block, "Hello, world!\n");

    char data[BLOCK_SIZE];
    read_block(file, block, data);

    printf("%s", data);

    free_block(block);

    return 0;
}