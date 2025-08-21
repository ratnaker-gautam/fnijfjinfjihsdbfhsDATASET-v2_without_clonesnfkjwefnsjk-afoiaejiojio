//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512
#define NUM_BLOCKS 1024
#define NUM_INODES 128

typedef struct {
    char name[32];
    int size;
    int blocks[10];
} inode;

typedef struct {
    int free;
    int next;
} block;

inode inodes[NUM_INODES];
block blocks[NUM_BLOCKS];

void init_filesystem() {
    // Initialize inodes
    for (int i = 0; i < NUM_INODES; i++) {
        inodes[i].size = 0;
        for (int j = 0; j < 10; j++) {
            inodes[i].blocks[j] = -1;
        }
    }

    // Initialize blocks
    for (int i = 0; i < NUM_BLOCKS; i++) {
        blocks[i].free = 1;
        blocks[i].next = -1;
    }
}

int create_file(char *name) {
    // Find a free inode
    int inode_index = -1;
    for (int i = 0; i < NUM_INODES; i++) {
        if (inodes[i].size == 0) {
            inode_index = i;
            break;
        }
    }

    if (inode_index == -1) {
        return -1; // No free inodes
    }

    // Set inode fields
    strcpy(inodes[inode_index].name, name);
    inodes[inode_index].size = 0;

    return inode_index;
}

int write_file(int inode_index, char *data, int size) {
    // Allocate blocks for the data
    int num_blocks = (size + BLOCK_SIZE - 1) / BLOCK_SIZE;
    int block_index = -1;
    for (int i = 0; i < num_blocks; i++) {
        // Find a free block
        for (int j = 0; j < NUM_BLOCKS; j++) {
            if (blocks[j].free) {
                block_index = j;
                break;
            }
        }

        if (block_index == -1) {
            return -1; // No free blocks
        }

        // Set block fields
        blocks[block_index].free = 0;
        blocks[block_index].next = -1;

        // Add block to inode
        inodes[inode_index].blocks[i] = block_index;
        inodes[inode_index].size += BLOCK_SIZE;
    }

    // Write data to blocks
    int offset = 0;
    for (int i = 0; i < num_blocks; i++) {
        int block_size = BLOCK_SIZE;
        if (i == num_blocks - 1) {
            block_size = size - offset;
        }

        memcpy(&blocks[inodes[inode_index].blocks[i]], &data[offset], block_size);
        offset += block_size;
    }

    return 0;
}

int read_file(int inode_index, char *data, int size) {
    // Read data from blocks
    int offset = 0;
    for (int i = 0; i < 10; i++) {
        if (inodes[inode_index].blocks[i] == -1) {
            break;
        }

        int block_index = inodes[inode_index].blocks[i];
        int block_size = BLOCK_SIZE;
        if (i == 9) {
            block_size = inodes[inode_index].size - offset;
        }

        memcpy(&data[offset], &blocks[block_index], block_size);
        offset += block_size;

        if (offset >= size) {
            break;
        }
    }

    return 0;
}

int main() {
    init_filesystem();

    int inode_index = create_file("test.txt");
    if (inode_index == -1) {
        printf("Error: No free inodes\n");
        return 1;
    }

    char data[] = "Hello, world!";
    int size = strlen(data);
    int result = write_file(inode_index, data, size);
    if (result == -1) {
        printf("Error: No free blocks\n");
        return 1;
    }

    char buffer[BLOCK_SIZE];
    result = read_file(inode_index, buffer, size);
    if (result == -1) {
        printf("Error: Cannot read file\n");
        return 1;
    }

    printf("File contents: %s\n", buffer);

    return 0;
}