//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512

typedef struct {
    char magic[2];
    int num_blocks;
    int block_size;
} superblock_t;

typedef struct {
    int inode_num;
    int size;
    int blocks[15];
} inode_t;

typedef struct {
    inode_t inode;
    char data[BLOCK_SIZE - sizeof(inode_t)];
} block_t;

int main(int argc, char *argv[]) {
    FILE *disk;
    superblock_t superblock;
    inode_t inode;
    block_t block;

    if (argc!= 2) {
        printf("Usage: %s <disk image>\n", argv[0]);
        return 1;
    }

    disk = fopen(argv[1], "rb");
    if (disk == NULL) {
        printf("Error opening disk image.\n");
        return 1;
    }

    // Read superblock
    fseek(disk, 0, SEEK_SET);
    fread(&superblock, sizeof(superblock), 1, disk);

    // Check if disk is valid
    if (strcmp(superblock.magic, "EXT2")!= 0) {
        printf("Invalid disk format.\n");
        fclose(disk);
        return 1;
    }

    // Read inode table
    for (int i = 0; i < superblock.num_blocks; i++) {
        fseek(disk, i * BLOCK_SIZE, SEEK_SET);
        fread(&inode, sizeof(inode), 1, disk);

        // Check if inode is allocated
        if (inode.size == 0)
            continue;

        // Check if inode is a file
        if (inode.inode_num!= 0)
            continue;

        // Read file data
        for (int j = 0; j < inode.size / BLOCK_SIZE; j++) {
            fseek(disk, (inode.inode_num - 1) * BLOCK_SIZE + j * BLOCK_SIZE, SEEK_SET);
            fread(&block, sizeof(block), 1, disk);

            printf("%s", block.data);
        }
    }

    fclose(disk);
    return 0;
}