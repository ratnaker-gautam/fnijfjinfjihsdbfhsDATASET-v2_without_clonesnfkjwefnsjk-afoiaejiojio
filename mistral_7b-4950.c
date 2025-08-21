//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10)
#define BUFFER_SIZE 4096

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source> <destination>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int src_fd = open(argv[1], O_RDONLY);
    if (src_fd < 0)
        die("Cannot open source file");

    struct stat src_stat;
    if (fstat(src_fd, &src_stat) < 0)
        die("Cannot get file statistics for source file");

    if (src_stat.st_size > MAX_FILE_SIZE) {
        fprintf(stderr, "Source file is too large\n");
        close(src_fd);
        return EXIT_FAILURE;
    }

    int dest_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (dest_fd < 0)
        die("Cannot open or create destination file");

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    off_t offset = 0;

    while ((bytes_read = read(src_fd, buffer, BUFFER_SIZE)) > 0) {
        if (write(dest_fd, buffer, bytes_read) != bytes_read)
            die("Write error");
        offset += bytes_read;
    }

    if (bytes_read < 0)
        die("Read error");

    close(src_fd);
    close(dest_fd);

    printf("Recovered %lld bytes from %s to %s\n", (long long)offset, argv[1], argv[2]);
    return EXIT_SUCCESS;
}