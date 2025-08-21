//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512
#define MAX_BLOCKS 1024
#define MAX_FILES 32

typedef struct {
    char name[32];
    int size;
    int blocks[MAX_BLOCKS];
} File;

typedef struct {
    File files[MAX_FILES];
    int num_files;
    int free_blocks[MAX_BLOCKS];
    int num_free_blocks;
} FileSystem;

FileSystem fs;

void init_fs() {
    fs.num_files = 0;
    fs.num_free_blocks = MAX_BLOCKS;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        fs.free_blocks[i] = i;
    }
}

int create_file(char *name) {
    if (fs.num_files >= MAX_FILES) {
        return -1;
    }
    strcpy(fs.files[fs.num_files].name, name);
    fs.files[fs.num_files].size = 0;
    fs.files[fs.num_files].blocks[0] = -1;
    fs.num_files++;
    return 0;
}

int delete_file(char *name) {
    int i;
    for (i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            break;
        }
    }
    if (i == fs.num_files) {
        return -1;
    }
    for (int j = 0; j < fs.files[i].size; j++) {
        fs.free_blocks[fs.num_free_blocks++] = fs.files[i].blocks[j];
    }
    fs.num_files--;
    for (int j = i; j < fs.num_files; j++) {
        fs.files[j] = fs.files[j + 1];
    }
    return 0;
}

int write_file(char *name, char *data, int size) {
    int i;
    for (i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            break;
        }
    }
    if (i == fs.num_files) {
        return -1;
    }
    if (fs.files[i].size + size > MAX_BLOCKS * BLOCK_SIZE) {
        return -1;
    }
    int num_blocks = (fs.files[i].size + size + BLOCK_SIZE - 1) / BLOCK_SIZE;
    if (num_blocks > fs.num_free_blocks) {
        return -1;
    }
    for (int j = 0; j < num_blocks; j++) {
        fs.files[i].blocks[j] = fs.free_blocks[--fs.num_free_blocks];
    }
    fs.files[i].size += size;
    memcpy(fs.files[i].blocks[fs.files[i].size / BLOCK_SIZE], data, size);
    return 0;
}

int read_file(char *name, char *data, int size) {
    int i;
    for (i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            break;
        }
    }
    if (i == fs.num_files) {
        return -1;
    }
    if (size > fs.files[i].size) {
        size = fs.files[i].size;
    }
    memcpy(data, fs.files[i].blocks[fs.files[i].size / BLOCK_SIZE], size);
    return size;
}

int main() {
    init_fs();
    create_file("test.txt");
    write_file("test.txt", "Hello, world!", 13);
    char data[13];
    read_file("test.txt", data, 13);
    printf("%s\n", data);
    delete_file("test.txt");
    return 0;
}