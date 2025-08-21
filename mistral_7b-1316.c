//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_FILE_SIZE (1024 * 1024)
#define BUFFER_SIZE (1024)

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <source_file> <destination_file>\n", argv[0]);
        exit(1);
    }

    int source_file_fd = open(argv[1], O_RDONLY);
    if (source_file_fd < 0) {
        perror("Error opening source file");
        exit(1);
    }

    struct stat file_stat;
    fstat(source_file_fd, &file_stat);

    int destination_file_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, file_stat.st_mode);
    if (destination_file_fd < 0) {
        perror("Error opening destination file");
        close(source_file_fd);
        exit(1);
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    while ((bytes_read = read(source_file_fd, buffer, BUFFER_SIZE)) > 0) {
        if (write(destination_file_fd, buffer, bytes_read) != bytes_read) {
            perror("Error writing to destination file");
            close(source_file_fd);
            close(destination_file_fd);
            exit(1);
        }
    }

    if (bytes_read < 0) {
        perror("Error reading from source file");
        close(source_file_fd);
        close(destination_file_fd);
        exit(1);
    }

    close(source_file_fd);
    close(destination_file_fd);

    printf("File copied successfully: %s -> %s\n", argv[1], argv[2]);

    return 0;
}