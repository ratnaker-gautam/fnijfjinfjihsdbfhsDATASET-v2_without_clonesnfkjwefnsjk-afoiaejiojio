//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SYSTEM_SIZE 1000000 // 1 MB
#define MAX_FILE_NAME_LENGTH 32

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int start_block;
} File;

typedef struct {
    char data[MAX_FILE_SYSTEM_SIZE];
    int next_free_block;
} Block;

Block fs[MAX_FILE_SYSTEM_SIZE];

int find_free_block() {
    int i;
    for (i = 0; i < MAX_FILE_SYSTEM_SIZE; i++) {
        if (fs[i].next_free_block == 0) {
            return i;
        }
    }
    return -1;
}

void init_file_system() {
    int i;
    for (i = 0; i < MAX_FILE_SYSTEM_SIZE; i++) {
        fs[i].next_free_block = i + 1;
    }
}

int create_file(char* name, int size) {
    int i, j;
    File file;
    strncpy(file.name, name, MAX_FILE_NAME_LENGTH);
    file.size = size;
    file.start_block = find_free_block();

    if (file.start_block == -1) {
        printf("Error: No free blocks available\n");
        return -1;
    }

    int num_blocks = (file.size + fs[file.start_block].data[0] - 1) / fs[file.start_block].data[0];

    for (i = file.start_block, j = 0; j < num_blocks; i++, j++) {
        fs[i].next_free_block = 0;
    }

    fs[file.start_block].data[0] = num_blocks;
    fs[file.start_block].data[1] = file.size;

    return 0;
}

int read_file(char* name, char* buffer, int size) {
    int i, j;
    File file;
    strncpy(file.name, name, MAX_FILE_NAME_LENGTH);

    int start_block = find_file(&file);

    if (start_block == -1) {
        printf("Error: File not found\n");
        return -1;
    }

    int num_blocks = fs[start_block].data[1] / fs[start_block].data[0];
    int block_index = start_block;

    for (i = 0; i < num_blocks; i++) {
        for (j = 0; j < fs[block_index].data[0]; j++) {
            buffer[i * fs[block_index].data[0] + j] = fs[block_index].data[2 + j];
        }
        block_index++;
    }

    return 0;
}

int find_file(File* file) {
    int i;
    for (i = 0; i < MAX_FILE_SYSTEM_SIZE; i++) {
        if (fs[i].next_free_block == 0 && strcmp(file->name, fs[i].data) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    init_file_system();
    create_file("test.txt", 10);
    read_file("test.txt", (char*)0x20000000, 10);
    return 0;
}