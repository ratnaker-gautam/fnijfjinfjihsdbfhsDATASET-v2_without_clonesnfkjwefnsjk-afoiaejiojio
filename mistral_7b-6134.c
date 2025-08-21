//MISTRAL-7B DATASET v1.0 Category: File system simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FILES 100
#define NUM_BLOCKS 1000
#define BLOCK_SIZE 100

typedef struct {
    int id;
    char name[20];
    int size;
    int location;
} File;

File files[NUM_FILES];
int free_blocks[NUM_BLOCKS];

void initialize() {
    int i;
    for (i = 0; i < NUM_BLOCKS; i++) {
        free_blocks[i] = i;
    }
    srand(time(NULL));
    for (i = 0; i < NUM_FILES; i++) {
        files[i].id = i;
        files[i].size = rand() % (NUM_BLOCKS * BLOCK_SIZE) + 1;
        files[i].location = -1;
    }
}

void print_files() {
    int i;
    printf("Files:\n");
    for (i = 0; i < NUM_FILES; i++) {
        printf("File %d: %s, Size: %d\n", files[i].id, files[i].name, files[i].size);
    }
}

void simulate() {
    int i, j, block_index;
    for (i = 0; i < NUM_FILES; i++) {
        if (files[i].location == -1) {
            block_index = find_free_block();
            files[i].location = block_index;
            free_blocks[block_index] = -1;
            for (j = 0; j < files[i].size / BLOCK_SIZE; j++) {
                free_blocks[block_index + j] = -2;
            }
        }
    }
}

int find_free_block() {
    int i;
    for (i = 0; i < NUM_BLOCKS && free_blocks[i] >= 0; i++);
    return i;
}

int main() {
    initialize();
    simulate();
    print_files();
    return 0;
}