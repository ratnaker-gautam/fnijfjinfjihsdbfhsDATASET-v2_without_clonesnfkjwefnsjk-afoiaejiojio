//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLKSIZE 512

typedef struct {
    char name[16];
    int size;
    int blocks[16];
} inode;

typedef struct {
    inode inodes[16];
    char data[16*BLKSIZE];
} disk;

disk mydisk;

void init_disk() {
    memset(&mydisk, 0, sizeof(disk));
    strcpy(mydisk.inodes[0].name, "root");
    mydisk.inodes[0].size = 0;
}

int find_inode(char *name) {
    for (int i = 0; i < 16; i++) {
        if (!strcmp(mydisk.inodes[i].name, name)) {
            return i;
        }
    }
    return -1;
}

int find_free_block() {
    for (int i = 0; i < 16*BLKSIZE; i++) {
        if (mydisk.data[i] == 0) {
            return i;
        }
    }
    return -1;
}

int create_file(char *name) {
    int inode = find_inode(name);
    if (inode != -1) {
        return -1;
    }
    for (int i = 0; i < 16; i++) {
        if (mydisk.inodes[i].name[0] == 0) {
            strcpy(mydisk.inodes[i].name, name);
            mydisk.inodes[i].size = 0;
            return i;
        }
    }
    return -1;
}

int write_file(char *name, char *data, int size) {
    int inode = find_inode(name);
    if (inode == -1) {
        return -1;
    }
    int blocks_needed = (size + BLKSIZE - 1) / BLKSIZE;
    if (blocks_needed > 16) {
        return -1;
    }
    for (int i = 0; i < blocks_needed; i++) {
        int block = find_free_block();
        if (block == -1) {
            return -1;
        }
        mydisk.inodes[inode].blocks[i] = block;
        memcpy(&mydisk.data[block*BLKSIZE], &data[i*BLKSIZE], BLKSIZE);
    }
    mydisk.inodes[inode].size = size;
    return 0;
}

int read_file(char *name, char *data, int size) {
    int inode = find_inode(name);
    if (inode == -1) {
        return -1;
    }
    int blocks_needed = (size + BLKSIZE - 1) / BLKSIZE;
    if (blocks_needed > 16) {
        return -1;
    }
    for (int i = 0; i < blocks_needed; i++) {
        int block = mydisk.inodes[inode].blocks[i];
        memcpy(&data[i*BLKSIZE], &mydisk.data[block*BLKSIZE], BLKSIZE);
    }
    return mydisk.inodes[inode].size;
}

int main() {
    init_disk();
    create_file("myfile");
    write_file("myfile", "Hello, world!", 13);
    char data[1024];
    int size = read_file("myfile", data, 1024);
    printf("%s\n", data);
    return 0;
}