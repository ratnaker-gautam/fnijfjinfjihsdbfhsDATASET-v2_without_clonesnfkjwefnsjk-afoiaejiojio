//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define BUFFER_SIZE 4096

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <source_file> <destination_file>\n", argv[0]);
        return 1;
    }

    char *source_file = argv[1];
    char *destination_file = argv[2];

    int source_fd = open(source_file, O_RDONLY);
    if (source_fd == -1) {
        printf("Error: Failed to open source file '%s'\n", source_file);
        return 1;
    }

    int destination_fd = open(destination_file, O_RDWR | O_CREAT);
    if (destination_fd == -1) {
        printf("Error: Failed to open destination file '%s'\n", destination_file);
        close(source_fd);
        return 1;
    }

    struct stat source_stat;
    if (fstat(source_fd, &source_stat) == -1) {
        printf("Error: Failed to get source file status\n");
        close(source_fd);
        close(destination_fd);
        return 1;
    }

    struct stat destination_stat;
    if (fstat(destination_fd, &destination_stat) == -1) {
        printf("Error: Failed to get destination file status\n");
        close(source_fd);
        close(destination_fd);
        return 1;
    }

    if (source_stat.st_size!= destination_stat.st_size) {
        printf("Error: Source and destination files have different sizes\n");
        close(source_fd);
        close(destination_fd);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    while (1) {
        int bytes_read = read(source_fd, buffer, BUFFER_SIZE);
        if (bytes_read <= 0) {
            break;
        }

        int bytes_written = write(destination_fd, buffer, bytes_read);
        if (bytes_written!= bytes_read) {
            printf("Error: Failed to write to destination file\n");
            close(source_fd);
            close(destination_fd);
            return 1;
        }
    }

    close(source_fd);
    close(destination_fd);

    printf("Files synchronized successfully\n");
    return 0;
}