//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define MAGIC_NUMBER 0xBADDCAFE
#define MAX_FILES 100

typedef struct {
    char name[256];
    size_t size;
} FileEntry;

typedef struct {
    unsigned int magic;
    size_t file_count;
    FileEntry files[MAX_FILES];
} Header;

void recover_files(const char *disk_image);
void write_file(const char *filename, unsigned char *data, size_t size);
void display_recovery_info(Header *header);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <disk_image>\n", argv[0]);
        return EXIT_FAILURE;
    }

    recover_files(argv[1]);
    return EXIT_SUCCESS;
}

void recover_files(const char *disk_image) {
    int fd = open(disk_image, O_RDONLY);
    if (fd == -1) {
        perror("Failed to open disk image");
        exit(EXIT_FAILURE);
    }

    Header header;
    if (read(fd, &header, sizeof(Header)) != sizeof(Header)) {
        perror("Failed to read header");
        close(fd);
        exit(EXIT_FAILURE);
    }

    if (header.magic != MAGIC_NUMBER) {
        fprintf(stderr, "Invalid disk image format\n");
        close(fd);
        exit(EXIT_FAILURE);
    }

    display_recovery_info(&header);

    for (size_t i = 0; i < header.file_count; i++) {
        unsigned char *buffer = (unsigned char *)malloc(header.files[i].size);
        if (buffer == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            close(fd);
            exit(EXIT_FAILURE);
        }

        if (read(fd, buffer, header.files[i].size) != header.files[i].size) {
            perror("Failed to read file data");
            free(buffer);
            close(fd);
            exit(EXIT_FAILURE);
        }

        write_file(header.files[i].name, buffer, header.files[i].size);
        free(buffer);
    }

    close(fd);
}

void write_file(const char *filename, unsigned char *data, size_t size) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        perror("Failed to create file");
        return;
    }

    size_t written = fwrite(data, sizeof(unsigned char), size, file);
    if (written != size) {
        perror("Failed to write file data");
    } else {
        printf("Recovered file: %s (%zu bytes)\n", filename, size);
    }

    fclose(file);
}

void display_recovery_info(Header *header) {
    printf("Recovery started...\n");
    printf("File count: %zu\n", header->file_count);
    printf("Files to recover:\n");
    for (size_t i = 0; i < header->file_count; i++) {
        printf("  [%zu] %s (%zu bytes)\n", i + 1, header->files[i].name, header->files[i].size);
    }
    printf("Proceeding with recovery...\n");
}