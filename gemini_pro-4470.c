//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: protected
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define BLOCK_SIZE 512
#define MAX_BLOCKS 1024
#define MAX_FILES 16
#define MAX_FILE_NAME_LENGTH 32

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    unsigned int size;
    unsigned int start_block;
} File;

typedef struct {
    unsigned char data[BLOCK_SIZE];
} Block;

File files[MAX_FILES];
Block blocks[MAX_BLOCKS];

int main() {
    // Create a file system image
    int fd = open("filesystem.img", O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Write the superblock
    unsigned int superblock[2];
    superblock[0] = MAX_BLOCKS;
    superblock[1] = MAX_FILES;
    if (write(fd, superblock, sizeof(superblock)) != sizeof(superblock)) {
        perror("write");
        return 1;
    }

    // Write the file table
    if (write(fd, files, sizeof(files)) != sizeof(files)) {
        perror("write");
        return 1;
    }

    // Write the blocks
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (write(fd, blocks, sizeof(blocks)) != sizeof(blocks)) {
            perror("write");
            return 1;
        }
    }

    // Close the file system image
    if (close(fd) < 0) {
        perror("close");
        return 1;
    }

    // Mount the file system image
    fd = open("filesystem.img", O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Read the superblock
    if (read(fd, superblock, sizeof(superblock)) != sizeof(superblock)) {
        perror("read");
        return 1;
    }

    // Read the file table
    if (read(fd, files, sizeof(files)) != sizeof(files)) {
        perror("read");
        return 1;
    }

    // Print the file system
    printf("File system:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].size > 0) {
            printf("  %s: %u bytes, starting at block %u\n", files[i].name, files[i].size, files[i].start_block);
        }
    }

    // Unmount the file system image
    if (close(fd) < 0) {
        perror("close");
        return 1;
    }

    return 0;
}