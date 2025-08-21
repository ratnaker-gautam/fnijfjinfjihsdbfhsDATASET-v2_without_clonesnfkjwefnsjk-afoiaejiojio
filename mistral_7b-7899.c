//MISTRAL-7B DATASET v1.0 Category: Error handling ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define MAX_BUFF_SIZE 4096

void die(const char *msg) {
    fprintf(stderr, "[Kernel Panic] %s\n", msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    int src_fd, dest_fd;
    char buff[MAX_BUFF_SIZE];
    struct stat src_stat, dest_stat;
    off_t src_file_size, dest_file_size;
    int bytes_read;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source_file> <destination_file>\n", argv[0]);
        die("Invalid number of arguments.");
    }

    if ((src_fd = open(argv[1], O_RDONLY)) < 0) {
        perror("Error opening source file.");
        die("Could not open source file.");
    }

    if (fstat(src_fd, &src_stat) < 0) {
        perror("Error getting source file stats.");
        close(src_fd);
        die("Could not get source file stats.");
    }

    src_file_size = src_stat.st_size;

    if ((dest_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH)) < 0) {
        perror("Error opening or creating destination file.");
        close(src_fd);
        die("Could not open or create destination file.");
    }

    if (fstat(dest_fd, &dest_stat) < 0) {
        perror("Error getting destination file stats.");
        close(src_fd);
        close(dest_fd);
        die("Could not get destination file stats.");
    }

    dest_file_size = dest_stat.st_size;

    if (dest_file_size != 0) {
        fprintf(stderr, "Destination file already exists and is not empty.\n");
        close(src_fd);
        close(dest_fd);
        die("Destination file already exists.");
    }

    while ((bytes_read = read(src_fd, buff, MAX_BUFF_SIZE)) > 0) {
        if (write(dest_fd, buff, bytes_read) != bytes_read) {
            perror("Error writing to destination file.");
            close(src_fd);
            close(dest_fd);
            die("Error writing to destination file.");
        }
    }

    if (bytes_read < 0) {
        perror("Error reading from source file.");
        close(src_fd);
        close(dest_fd);
        die("Error reading from source file.");
    }

    if (close(src_fd) < 0) {
        perror("Error closing source file.");
        close(dest_fd);
        die("Error closing source file.");
    }

    if (close(dest_fd) < 0) {
        perror("Error closing destination file.");
        die("Error closing destination file.");
    }

    if (src_file_size != dest_file_size) {
        fprintf(stderr, "Error: Source file and destination file size mismatch.\n");
        die("Source file and destination file size mismatch.");
    }

    printf("[Kernel Success] File copied successfully: %s -> %s\n", argv[1], argv[2]);

    return EXIT_SUCCESS;
}