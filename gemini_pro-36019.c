//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>

#define SECTOR_SIZE 512
#define BLOCK_SIZE 4096

typedef struct {
    uint64_t offset;
    uint64_t size;
    uint8_t  *data;
} data_block;

typedef struct {
    char        *path;
    data_block *blocks;
    uint64_t    num_blocks;
} data_file;

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    data_file file;

    if (file_open(&file, argv[1]) == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    if (file_read(&file) == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    if (file_write(&file) == -1) {
        perror("write");
        return EXIT_FAILURE;
    }

    file_close(&file);

    return EXIT_SUCCESS;
}

int file_open(data_file *file, char *path) {
    file->path = path;
    file->blocks = NULL;
    file->num_blocks = 0;
    return 0;
}

int file_read(data_file *file) {
    FILE *fp;

    if ((fp = fopen(file->path, "rb")) == NULL) {
        return -1;
    }

    uint64_t offset = 0;
    uint64_t size = 0;
    while ((size = fread(NULL, 1, BLOCK_SIZE, fp)) > 0) {
        data_block block;
        block.offset = offset;
        block.size = size;
        block.data = malloc(size);

        if (block.data == NULL) {
            return -1;
        }

        fseek(fp, offset, SEEK_SET);
        fread(block.data, 1, size, fp);

        file->blocks = realloc(file->blocks, (file->num_blocks + 1) * sizeof(data_block));
        file->blocks[file->num_blocks] = block;
        file->num_blocks++;

        offset += size;
    }

    fclose(fp);
    return 0;
}

int file_write(data_file *file) {
    FILE *fp;

    if ((fp = fopen(file->path, "wb")) == NULL) {
        return -1;
    }

    for (uint64_t i = 0; i < file->num_blocks; i++) {
        fseek(fp, file->blocks[i].offset, SEEK_SET);
        fwrite(file->blocks[i].data, 1, file->blocks[i].size, fp);
    }

    fclose(fp);
    return 0;
}

void file_close(data_file *file) {
    for (uint64_t i = 0; i < file->num_blocks; i++) {
        free(file->blocks[i].data);
    }

    free(file->blocks);
}