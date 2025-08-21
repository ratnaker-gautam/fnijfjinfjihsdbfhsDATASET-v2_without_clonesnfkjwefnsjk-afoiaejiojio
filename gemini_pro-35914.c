//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BLOCK_SIZE 1024

typedef struct {
    char *data;
    int size;
} Block;

typedef struct {
    Block *blocks;
    int num_blocks;
} File;

File *open_file(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        return NULL;
    }

    File *file = malloc(sizeof(File));
    if (file == NULL) {
        fclose(fp);
        return NULL;
    }

    file->num_blocks = 0;
    file->blocks = NULL;

    char buffer[MAX_BLOCK_SIZE];
    while (fread(buffer, MAX_BLOCK_SIZE, 1, fp) == 1) {
        Block *block = malloc(sizeof(Block));
        if (block == NULL) {
            free(file->blocks);
            free(file);
            fclose(fp);
            return NULL;
        }

        block->data = malloc(MAX_BLOCK_SIZE);
        if (block->data == NULL) {
            free(block);
            free(file->blocks);
            free(file);
            fclose(fp);
            return NULL;
        }

        memcpy(block->data, buffer, MAX_BLOCK_SIZE);
        block->size = MAX_BLOCK_SIZE;

        file->num_blocks++;
        file->blocks = realloc(file->blocks, file->num_blocks * sizeof(Block));
        if (file->blocks == NULL) {
            free(block->data);
            free(block);
            free(file->blocks);
            free(file);
            fclose(fp);
            return NULL;
        }

        file->blocks[file->num_blocks - 1] = *block;
    }

    fclose(fp);

    return file;
}

void close_file(File *file) {
    for (int i = 0; i < file->num_blocks; i++) {
        free(file->blocks[i].data);
    }

    free(file->blocks);
    free(file);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return -1;
    }

    File *file = open_file(argv[1]);
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return -1;
    }

    for (int i = 0; i < file->num_blocks; i++) {
        fwrite(file->blocks[i].data, file->blocks[i].size, 1, stdout);
    }

    close_file(file);

    return 0;
}