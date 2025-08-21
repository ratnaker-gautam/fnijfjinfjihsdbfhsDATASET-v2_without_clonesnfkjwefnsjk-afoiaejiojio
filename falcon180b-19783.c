//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define BLOCK_SIZE 512
#define DATA_OFFSET 0x200
#define FILE_HEADER_SIZE 512

typedef struct {
    char magic[4];
    int file_size;
    int block_size;
    int num_blocks;
    int num_files;
} file_header_t;

typedef struct {
    char filename[64];
    int size;
    int start_block;
} directory_entry_t;

int main(int argc, char *argv[]) {
    int fd, i;
    char *filename = argv[1];
    char buffer[BLOCK_SIZE];
    file_header_t *header;
    directory_entry_t *entry;
    int num_entries;

    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    lseek(fd, 0, SEEK_SET);
    read(fd, buffer, FILE_HEADER_SIZE);
    header = (file_header_t *)buffer;

    if (memcmp(header->magic, "DATA", 4)!= 0) {
        printf("Error: Invalid file format.\n");
        return 1;
    }

    num_entries = header->num_files;
    lseek(fd, DATA_OFFSET, SEEK_SET);

    for (i = 0; i < num_entries; i++) {
        read(fd, buffer, BLOCK_SIZE);
        entry = (directory_entry_t *)buffer;

        printf("Filename: %s\n", entry->filename);
        printf("Size: %d bytes\n", entry->size);
        printf("Start block: %d\n", entry->start_block);
        printf("\n");
    }

    close(fd);
    return 0;
}