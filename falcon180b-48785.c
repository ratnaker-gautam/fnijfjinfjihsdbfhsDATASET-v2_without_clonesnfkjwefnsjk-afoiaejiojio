//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

typedef struct {
    int inode;
    int size;
    int blocks;
} super_block;

typedef struct {
    int inode;
    int size;
} inode_table;

typedef struct {
    int size;
    int data[1024];
} data_block;

void read_super_block(int fd, super_block *sb) {
    lseek(fd, 0, SEEK_SET);
    read(fd, sb, sizeof(super_block));
}

void read_inode_table(int fd, int inode, inode_table *it) {
    lseek(fd, (inode * sizeof(inode_table)), SEEK_SET);
    read(fd, it, sizeof(inode_table));
}

void read_data_block(int fd, int inode, int block, data_block *db) {
    lseek(fd, (inode * sizeof(super_block) + (block * sizeof(data_block))), SEEK_SET);
    read(fd, db, sizeof(data_block));
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        printf("Error: Cannot open file %s\n", argv[1]);
        exit(2);
    }

    super_block sb;
    read_super_block(fd, &sb);

    printf("Super block:\n");
    printf("Inode: %d\n", sb.inode);
    printf("Size: %d\n", sb.size);

    int free_inodes = 0;
    for (int i = 0; i < sb.size; i++) {
        inode_table it;
        read_inode_table(fd, i, &it);

        if (it.inode == 0) {
            free_inodes++;
        }
    }

    printf("Free inodes: %d\n", free_inodes);

    close(fd);
    return 0;
}