//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define FILE_MAGIC "Gnome's Garden"
#define BLOCK_SIZE 512

typedef struct {
    int magic;
    char name[50];
    off_t offset;
    size_t size;
} FileMeta;

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <corrupted_file>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return 1;
    }

    char buffer[BLOCK_SIZE];
    FileMeta file_header;

    // Read magic number
    read(fd, &file_header.magic, sizeof(int));
    if (file_header.magic != *((int *)FILE_MAGIC)) {
        printf("Invalid file magic number\n");
        close(fd);
        return 1;
    }

    // Read file metadata
    read(fd, &file_header, sizeof(FileMeta));

    // Check if file size is correct
    off_t expected_size = lseek(fd, file_header.offset, SEEK_SET);
    if (expected_size != file_header.size) {
        printf("Invalid file size\n");
        close(fd);
        return 1;
    }

    // All checks passed, let's recover the file!
    char *recovered_file = malloc(file_header.size);

    // Read the file data block by block
    lseek(fd, file_header.offset, SEEK_SET);
    size_t bytes_read = 0;
    while (bytes_read < file_header.size) {
        size_t bytes_to_read = file_header.size - bytes_read;
        if (bytes_to_read > BLOCK_SIZE)
            bytes_to_read = BLOCK_SIZE;

        read(fd, &buffer, bytes_to_read);
        memcpy(recovered_file + bytes_read, &buffer, bytes_to_read);
        bytes_read += bytes_to_read;
    }

    // Write the recovered file to a new location
    char *new_filename = malloc(strlen(file_header.name) + 10);
    strcpy(new_filename, file_header.name);
    strcat(new_filename, "_recovered.bin");

    int out_fd = open(new_filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    write(out_fd, recovered_file, file_header.size);
    close(out_fd);

    printf("File '%s' recovered to '%s'\n", file_header.name, new_filename);

    free(new_filename);
    free(recovered_file);
    close(fd);

    return 0;
}