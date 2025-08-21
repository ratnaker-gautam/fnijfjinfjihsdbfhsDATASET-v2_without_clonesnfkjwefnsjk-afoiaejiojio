//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: artistic
// Canvas: A kaleidoscope of bits, where data dances in vibrant hues.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 1024
#define NUM_BLOCKS 1000

// File system's palette of structures.
typedef struct {
    char name[256];
    int size;
    int start_block;
} File;

typedef struct {
    int free;
} Block;

// Our masterpiece: the file system itself.
File files[NUM_BLOCKS];
Block blocks[NUM_BLOCKS];
int num_files, num_blocks;

// Brushstrokes that paint the canvas: system calls.
void create(char *name, int size) {
    if (num_files >= NUM_BLOCKS) {
        printf("Canvas is full, no more masterpieces can be created.\n");
        return;
    }

    int blocks_needed = (size + BLOCK_SIZE - 1) / BLOCK_SIZE;
    if (blocks_needed > num_blocks) {
        printf("Not enough space on the canvas for this masterpiece.\n");
        return;
    }

    int start_block = -1;
    for (int i = 0; i < num_blocks; i++) {
        if (blocks[i].free) {
            if (start_block == -1) {
                start_block = i;
            }
            blocks_needed--;
        } else if (blocks_needed == 0) {
            break;
        }
    }

    if (start_block == -1) {
        printf("Could not find contiguous space for this masterpiece.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    files[num_files].start_block = start_block;

    for (int i = start_block; i < start_block + blocks_needed; i++) {
        blocks[i].free = 0;
    }

    num_files++;
    printf("Masterpiece created: %s\n", name);
}

void read(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Reading masterpiece: %s\n", name);
            for (int j = files[i].start_block; j < files[i].start_block + files[i].size / BLOCK_SIZE; j++) {
                printf("%d ", blocks[j].free);
            }
            printf("\n");
            return;
        }
    }

    printf("Masterpiece not found: %s\n", name);
}

void delete(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Deleting masterpiece: %s\n", name);
            for (int j = files[i].start_block; j < files[i].start_block + files[i].size / BLOCK_SIZE; j++) {
                blocks[j].free = 1;
            }
            num_files--;
            memmove(&files[i], &files[i + 1], (num_files - i) * sizeof(File));
            return;
        }
    }

    printf("Masterpiece not found: %s\n", name);
}

void list() {
    printf("Masterpieces on the canvas:\n");
    for (int i = 0; i < num_files; i++) {
        printf("%s\n", files[i].name);
    }
}

int main() {
    // Initialize the canvas.
    memset(blocks, 1, sizeof(blocks));
    num_blocks = NUM_BLOCKS;

    // Paint the canvas with system calls.
    create("Mona Lisa", 10000);
    create("Starry Night", 5000);
    create("Guernica", 8000);
    create("The Scream", 3000);
    create("American Gothic", 2000);

    read("Mona Lisa");
    read("Starry Night");

    delete("Guernica");

    list();

    return 0;
}