//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

void sync_files(const char *source_path, const char *dest_path) {
    int source_fd, dest_fd;
    char buffer[BUFFER_SIZE];
    struct stat source_stat, dest_stat;

    if ((source_fd = open(source_path, O_RDONLY)) == -1) {
        fprintf(stderr, "Error: could not open source file\n");
        exit(1);
    }

    if (fstat(source_fd, &source_stat) == -1) {
        fprintf(stderr, "Error: could not get source file status\n");
        exit(1);
    }

    if ((dest_fd = open(dest_path, O_WRONLY | O_CREAT | O_TRUNC, source_stat.st_mode)) == -1) {
        fprintf(stderr, "Error: could not open destination file\n");
        exit(1);
    }

    memset(buffer, 0, BUFFER_SIZE);

    while ((read(source_fd, buffer, BUFFER_SIZE)) > 0) {
        if (write(dest_fd, buffer, BUFFER_SIZE)!= BUFFER_SIZE) {
            fprintf(stderr, "Error: could not write to destination file\n");
            exit(1);
        }
    }

    close(source_fd);
    close(dest_fd);
}

int main(int argc, char *argv[]) {
    if (argc!= 4) {
        fprintf(stderr, "Usage: %s <source_file> <dest_file>\n", argv[0]);
        exit(1);
    }

    sync_files(argv[1], argv[2]);

    return 0;
}