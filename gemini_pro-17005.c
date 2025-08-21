//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define BLOCK_SIZE 512

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input file> <output file>\n", argv[0]);
        exit(1);
    }

    int input_fd = open(argv[1], O_RDONLY);
    if (input_fd == -1) {
        perror("open input file");
        exit(1);
    }

    int output_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (output_fd == -1) {
        perror("open output file");
        exit(1);
    }

    struct stat input_stat;
    if (fstat(input_fd, &input_stat) == -1) {
        perror("fstat input file");
        exit(1);
    }

    char buffer[BLOCK_SIZE];
    size_t bytes_read;
    while ((bytes_read = read(input_fd, buffer, BLOCK_SIZE)) > 0) {
        if (write(output_fd, buffer, bytes_read) == -1) {
            perror("write output file");
            exit(1);
        }
    }

    if (bytes_read == -1) {
        perror("read input file");
        exit(1);
    }

    close(input_fd);
    close(output_fd);

    return 0;
}