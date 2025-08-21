//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 256
#define MAX_BLOCK_SIZE 4096
#define MAX_BLOCKS_PER_FILE 1024
#define MAX_BLOCKS 1000000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int blocks[MAX_BLOCKS_PER_FILE];
} file_t;

typedef struct {
    int size;
    int free_blocks[MAX_BLOCKS];
} block_map_t;

file_t files[MAX_FILES];
block_map_t block_map;

int create_file(char *name) {
    int i;

    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, "") == 0) {
            strcpy(files[i].name, name);
            files[i].size = 0;
            return i;
        }
    }

    return -1;
}

int open_file(char *name) {
    int i;

    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

int read_block(int file_index, int block_index, void *buffer) {
    if (file_index < 0 || file_index >= MAX_FILES) {
        errno = EBADF;
        return -1;
    }

    if (block_index < 0 || block_index >= MAX_BLOCKS_PER_FILE) {
        errno = EINVAL;
        return -1;
    }

    memcpy(buffer, files[file_index].blocks[block_index], MAX_BLOCK_SIZE);

    return 0;
}

int write_block(int file_index, int block_index, void *buffer) {
    if (file_index < 0 || file_index >= MAX_FILES) {
        errno = EBADF;
        return -1;
    }

    if (block_index < 0 || block_index >= MAX_BLOCKS_PER_FILE) {
        errno = EINVAL;
        return -1;
    }

    memcpy(files[file_index].blocks[block_index], buffer, MAX_BLOCK_SIZE);

    files[file_index].size = block_index + 1;

    return 0;
}

int close_file(int file_index) {
    if (file_index < 0 || file_index >= MAX_FILES) {
        errno = EBADF;
        return -1;
    }

    strcpy(files[file_index].name, "");
    files[file_index].size = 0;

    return 0;
}

int main() {
    int i;

    for (i = 0; i < MAX_FILES; i++) {
        strcpy(files[i].name, "");
        files[i].size = 0;
    }

    for (i = 0; i < MAX_BLOCKS; i++) {
        block_map.free_blocks[i] = i;
    }

    block_map.size = MAX_BLOCKS;

    while (1) {
        char command[256];
        char args[256];

        printf("> ");
        fgets(command, sizeof(command), stdin);

        if (strcmp(command, "create ") == 0) {
            sscanf(command, "create %s", args);
            int file_index = create_file(args);
            if (file_index == -1) {
                printf("Error creating file: %s\n", strerror(errno));
            } else {
                printf("File created: %s\n", files[file_index].name);
            }
        } else if (strcmp(command, "open ") == 0) {
            sscanf(command, "open %s", args);
            int file_index = open_file(args);
            if (file_index == -1) {
                printf("Error opening file: %s\n", strerror(errno));
            } else {
                printf("File opened: %s\n", files[file_index].name);
            }
        } else if (strcmp(command, "read ") == 0) {
            sscanf(command, "read %s %d %p", args, &i, &block_map.free_blocks[i]);
            int file_index = open_file(args);
            if (file_index == -1) {
                printf("Error opening file: %s\n", strerror(errno));
            } else {
                char buffer[MAX_BLOCK_SIZE];
                int ret = read_block(file_index, i, buffer);
                if (ret == -1) {
                    printf("Error reading block: %s\n", strerror(errno));
                } else {
                    printf("Block read: %s\n", buffer);
                }
            }
        } else if (strcmp(command, "write ") == 0) {
            sscanf(command, "write %s %d %p", args, &i, &block_map.free_blocks[i]);
            int file_index = open_file(args);
            if (file_index == -1) {
                printf("Error opening file: %s\n", strerror(errno));
            } else {
                char buffer[MAX_BLOCK_SIZE];
                int ret = write_block(file_index, i, buffer);
                if (ret == -1) {
                    printf("Error writing block: %s\n", strerror(errno));
                } else {
                    printf("Block written: %s\n", buffer);
                }
            }
        } else if (strcmp(command, "close ") == 0) {
            sscanf(command, "close %s", args);
            int file_index = open_file(args);
            if (file_index == -1) {
                printf("Error opening file: %s\n", strerror(errno));
            } else {
                int ret = close_file(file_index);
                if (ret == -1) {
                    printf("Error closing file: %s\n", strerror(errno));
                } else {
                    printf("File closed: %s\n", files[file_index].name);
                }
            }
        } else if (strcmp(command, "quit") == 0) {
            break;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    return 0;
}