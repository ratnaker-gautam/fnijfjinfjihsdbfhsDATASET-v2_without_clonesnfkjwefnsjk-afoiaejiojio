//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512
#define NUM_BLOCKS 1024

typedef struct {
    char name[32];
    int size;
    int blocks[NUM_BLOCKS];
} file;

typedef struct {
    file files[NUM_BLOCKS];
    int free_blocks[NUM_BLOCKS];
} filesystem;

filesystem fs;

void init_filesystem() {
    for (int i = 0; i < NUM_BLOCKS; i++) {
        fs.free_blocks[i] = i;
    }
}

int create_file(char *name, int size) {
    if (size > NUM_BLOCKS) {
        return -1;
    }

    int file_index = -1;
    for (int i = 0; i < NUM_BLOCKS; i++) {
        if (fs.files[i].size == 0) {
            file_index = i;
            break;
        }
    }

    if (file_index == -1) {
        return -1;
    }

    strcpy(fs.files[file_index].name, name);
    fs.files[file_index].size = size;

    for (int i = 0; i < size; i++) {
        fs.files[file_index].blocks[i] = fs.free_blocks[i];
        fs.free_blocks[i] = -1;
    }

    return file_index;
}

int open_file(char *name) {
    for (int i = 0; i < NUM_BLOCKS; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

int read_file(int file_index, char *buffer, int block_index) {
    if (file_index == -1 || block_index >= fs.files[file_index].size) {
        return -1;
    }

    int block_number = fs.files[file_index].blocks[block_index];
    FILE *file = fopen("disk.img", "rb");
    fseek(file, block_number * BLOCK_SIZE, SEEK_SET);
    fread(buffer, BLOCK_SIZE, 1, file);
    fclose(file);

    return 0;
}

int write_file(int file_index, char *buffer, int block_index) {
    if (file_index == -1 || block_index >= fs.files[file_index].size) {
        return -1;
    }

    int block_number = fs.files[file_index].blocks[block_index];
    FILE *file = fopen("disk.img", "wb");
    fseek(file, block_number * BLOCK_SIZE, SEEK_SET);
    fwrite(buffer, BLOCK_SIZE, 1, file);
    fclose(file);

    return 0;
}

int close_file(int file_index) {
    if (file_index == -1) {
        return -1;
    }

    for (int i = 0; i < fs.files[file_index].size; i++) {
        fs.free_blocks[fs.files[file_index].blocks[i]] = fs.files[file_index].blocks[i];
    }

    fs.files[file_index].size = 0;

    return 0;
}

int delete_file(char *name) {
    int file_index = open_file(name);
    if (file_index == -1) {
        return -1;
    }

    close_file(file_index);

    return 0;
}

int main() {
    init_filesystem();

    int file_index = create_file("myfile.txt", 10);
    if (file_index == -1) {
        printf("Error creating file\n");
        return -1;
    }

    char buffer[BLOCK_SIZE];
    for (int i = 0; i < 10; i++) {
        sprintf(buffer, "Block %d", i);
        write_file(file_index, buffer, i);
    }

    for (int i = 0; i < 10; i++) {
        read_file(file_index, buffer, i);
        printf("%s\n", buffer);
    }

    delete_file("myfile.txt");

    return 0;
}