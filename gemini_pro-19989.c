//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BLOCKS 1024
#define BLOCK_SIZE 1024

typedef struct {
    char name[16];
    int size;
    int blocks[MAX_BLOCKS];
} file_t;

typedef struct {
    int block_map[MAX_BLOCKS];
} disk_t;

disk_t disk;
file_t files[16];
int num_files = 0;

void init_disk() {
    for (int i = 0; i < MAX_BLOCKS; i++) {
        disk.block_map[i] = 0;
    }
}

int create_file(char *name, int size) {
    if (num_files >= 16) {
        return -1;
    }

    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            return -1;
        }
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;

    int blocks_needed = (size + BLOCK_SIZE - 1) / BLOCK_SIZE;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (disk.block_map[i] == 0) {
            for (int j = 0; j < blocks_needed; j++) {
                if (disk.block_map[i + j] == 0) {
                    files[num_files].blocks[j] = i + j;
                    disk.block_map[i + j] = 1;
                } else {
                    for (int k = 0; k < j; k++) {
                        disk.block_map[files[num_files].blocks[k]] = 0;
                    }
                    return -1;
                }
            }

            num_files++;
            return 0;
        }
    }

    return -1;
}

int delete_file(char *name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            for (int j = 0; j < files[i].size / BLOCK_SIZE + 1; j++) {
                disk.block_map[files[i].blocks[j]] = 0;
            }

            for (int j = i + 1; j < num_files; j++) {
                files[j - 1] = files[j];
            }

            num_files--;
            return 0;
        }
    }

    return -1;
}

int read_file(char *name, char *buffer, int size) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (size > files[i].size) {
                size = files[i].size;
            }

            for (int j = 0; j < size / BLOCK_SIZE + 1; j++) {
                fseek(stdin, files[i].blocks[j] * BLOCK_SIZE, SEEK_SET);
                fread(buffer + j * BLOCK_SIZE, 1, BLOCK_SIZE, stdin);
            }

            return size;
        }
    }

    return -1;
}

int write_file(char *name, char *buffer, int size) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (size > files[i].size) {
                for (int j = files[i].size / BLOCK_SIZE + 1; j < size / BLOCK_SIZE + 1; j++) {
                    int block = -1;
                    for (int k = 0; k < MAX_BLOCKS; k++) {
                        if (disk.block_map[k] == 0) {
                            block = k;
                            break;
                        }
                    }

                    if (block == -1) {
                        return -1;
                    }

                    files[i].blocks[j] = block;
                    disk.block_map[block] = 1;
                }

                files[i].size = size;
            }

            for (int j = 0; j < size / BLOCK_SIZE + 1; j++) {
                fseek(stdin, files[i].blocks[j] * BLOCK_SIZE, SEEK_SET);
                fwrite(buffer + j * BLOCK_SIZE, 1, BLOCK_SIZE, stdin);
            }

            return size;
        }
    }

    return -1;
}

int main() {
    init_disk();

    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        char name[16];
        sprintf(name, "file%d", i);

        int size = rand() % 1024 + 1;

        if (create_file(name, size) != 0) {
            printf("Error creating file %s\n", name);
        }
    }

    for (int i = 0; i < num_files; i++) {
        char buffer[BLOCK_SIZE];

        for (int j = 0; j < files[i].size / BLOCK_SIZE + 1; j++) {
            fseek(stdin, files[i].blocks[j] * BLOCK_SIZE, SEEK_SET);
            fread(buffer, 1, files[i].size % BLOCK_SIZE, stdin);
        }
    }

    return 0;
}