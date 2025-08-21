//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_BLOCKS 1024
#define BLOCK_SIZE 1024

struct block {
    char data[BLOCK_SIZE];
    int next;
};

struct inode {
    int size;
    int blocks[MAX_BLOCKS];
};

struct directory {
    char name[256];
    int inode;
};

struct file_system {
    struct inode inodes[MAX_BLOCKS];
    struct block blocks[MAX_BLOCKS];
    struct directory directories[MAX_BLOCKS];
    int free_blocks;
};

struct file_system fs;

int main() {
    // Initialize the file system
    fs.free_blocks = MAX_BLOCKS;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        fs.blocks[i].next = -1;
    }

    // Create a root directory
    struct directory root_directory;
    strcpy(root_directory.name, "/");
    root_directory.inode = 0;
    fs.directories[0] = root_directory;

    // Create a file in the root directory
    struct inode file_inode;
    file_inode.size = 0;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        file_inode.blocks[i] = -1;
    }
    fs.inodes[0] = file_inode;

    struct directory file_directory;
    strcpy(file_directory.name, "file.txt");
    file_directory.inode = 0;
    fs.directories[1] = file_directory;

    // Write data to the file
    char data[] = "Hello, world!";
    int fd = open("file.txt", O_WRONLY | O_CREAT, 0644);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }
    int bytes_written = write(fd, data, strlen(data));
    if (bytes_written == -1) {
        perror("write");
        return EXIT_FAILURE;
    }
    close(fd);

    // Read data from the file
    char buffer[BLOCK_SIZE];
    fd = open("file.txt", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }
    int bytes_read = read(fd, buffer, BLOCK_SIZE);
    if (bytes_read == -1) {
        perror("read");
        return EXIT_FAILURE;
    }
    close(fd);

    // Print the data from the file
    printf("%s", buffer);

    return EXIT_SUCCESS;
}