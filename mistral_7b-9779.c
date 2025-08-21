//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <stdbool.h>
#include <stdint.h>

#define MAGIC_NUMBER 0xdeadbeef
#define HEADER_SIZE 0x10
#define DATA_SIZE 0xffffffff

typedef struct {
    uint32_t magic;
    uint32_t header_size;
    uint32_t data_size;
    char name[50];
} metadata_t;

bool check_magic(uint32_t magic) {
    return magic == MAGIC_NUMBER;
}

metadata_t extract_metadata(int fd) {
    metadata_t metadata;
    read(fd, &metadata.magic, sizeof(metadata.magic));
    read(fd, &metadata.header_size, sizeof(metadata.header_size));
    read(fd, &metadata.data_size, sizeof(metadata.data_size));
    read(fd, metadata.name, sizeof(metadata.name));
    return metadata;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    metadata_t metadata = extract_metadata(fd);
    close(fd);

    if (!check_magic(metadata.magic)) {
        printf("Invalid magic number\n");
        exit(EXIT_FAILURE);
    }

    printf("File name: %s\n", metadata.name);
    printf("Header size: %u\n", metadata.header_size);
    printf("Data size: %llu\n", (unsigned long long)metadata.data_size);

    // Use extracted metadata for further processing if needed

    return EXIT_SUCCESS;
}