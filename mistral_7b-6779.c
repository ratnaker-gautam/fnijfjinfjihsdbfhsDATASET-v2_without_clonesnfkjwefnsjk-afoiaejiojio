//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_BUFFER_SIZE 4096
#define FILE_PERMISSIONS 0644

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    int fd;
    char *filename;
    char buffer[MAX_BUFFER_SIZE];
    size_t read_bytes;
    off_t file_size;
    struct stat file_stat;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    filename = argv[1];

    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        die("Failed to open file: ");
    }

    if (fstat(fd, &file_stat) == -1) {
        die("Failed to get file status: ");
    }

    file_size = file_stat.st_size;
    if (file_size > MAX_BUFFER_SIZE) {
        fprintf(stderr, "File is too large to read in one go: %ld bytes\n", file_size);
        close(fd);
        exit(EXIT_FAILURE);
    }

    read_bytes = read(fd, buffer, file_size);
    if (read_bytes != file_size) {
        die("Failed to read file completely: ");
    }

    close(fd);

    // Perform some checks on the file content here...

    fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, FILE_PERMISSIONS);
    if (fd == -1) {
        die("Failed to open file for writing: ");
    }

    if (write(fd, buffer, file_size) != file_size) {
        die("Failed to write file completely: ");
    }

    close(fd);

    printf("File %s processed successfully.\n", filename);

    return EXIT_SUCCESS;
}