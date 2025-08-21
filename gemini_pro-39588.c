//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

struct metadata {
    uint32_t size;
    uint32_t type;
    uint32_t offset;
};

struct file {
    uint8_t *data;
    size_t size;
};

struct metadata *get_metadata(struct file *file) {
    if (file->size < sizeof(struct metadata)) {
        return NULL;
    }

    return (struct metadata *)(file->data + file->size - sizeof(struct metadata));
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    struct file file;
    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    fseek(fp, 0, SEEK_END);
    file.size = ftell(fp);
    rewind(fp);

    file.data = malloc(file.size);
    if (file.data == NULL) {
        perror("malloc");
        fclose(fp);
        return EXIT_FAILURE;
    }

    fread(file.data, file.size, 1, fp);
    fclose(fp);

    struct metadata *metadata = get_metadata(&file);
    if (metadata == NULL) {
        fprintf(stderr, "Invalid file format\n");
        free(file.data);
        return EXIT_FAILURE;
    }

    printf("Size: %u\n", metadata->size);
    printf("Type: %u\n", metadata->type);
    printf("Offset: %u\n", metadata->offset);

    free(file.data);
    return EXIT_SUCCESS;
}