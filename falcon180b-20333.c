//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

typedef struct {
    char magic[2];
    int version;
    int num_inodes;
    int inode_size;
    int block_size;
    int num_blocks;
} super_block;

typedef struct {
    int type;
    int size;
    int num_blocks;
    int block[12];
} inode;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <device>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        printf("Error opening device.\n");
        return 1;
    }

    super_block sb;
    read(fd, &sb, sizeof(super_block));

    printf("Super Block:\n");
    printf("Magic: %s\n", sb.magic);
    printf("Version: %d\n", sb.version);
    printf("Num Inodes: %d\n", sb.num_inodes);
    printf("Inode Size: %d\n", sb.inode_size);
    printf("Block Size: %d\n", sb.block_size);
    printf("Num Blocks: %d\n", sb.num_blocks);

    inode inode_table[sb.num_inodes];
    lseek(fd, sb.inode_size * (sb.num_inodes - 1), SEEK_SET);
    read(fd, inode_table, sb.inode_size * sb.num_inodes);

    for (int i = 0; i < sb.num_inodes; i++) {
        if (inode_table[i].type == 0) {
            printf("Unused Inode %d\n", i);
        } else {
            printf("Inode %d:\n", i);
            printf("Type: %d\n", inode_table[i].type);
            printf("Size: %d\n", inode_table[i].size);
            printf("Num Blocks: %d\n", inode_table[i].num_blocks);
            for (int j = 0; j < inode_table[i].num_blocks; j++) {
                printf("Block %d: %d\n", j, inode_table[i].block[j]);
            }
        }
    }

    close(fd);
    return 0;
}