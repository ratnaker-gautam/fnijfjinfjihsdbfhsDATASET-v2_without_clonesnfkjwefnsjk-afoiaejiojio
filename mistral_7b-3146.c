//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_FILE_SIZE 1024 * 1024
#define BUFFER_SIZE 256

int main(int argc, char *argv[]) {
    int fd = -1;
    char *filename = NULL;
    char *buffer = NULL;
    size_t bytes_read = 0;
    size_t bytes_written = 0;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    filename = argv[1];
    fd = open(filename, O_RDONLY);

    if (fd < 0) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    buffer = malloc(BUFFER_SIZE);

    if (buffer == NULL) {
        perror("Error allocating memory for buffer");
        close(fd);
        exit(EXIT_FAILURE);
    }

    filename = argv[2];
    int output_file = open(filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    if (output_file < 0) {
        perror("Error opening or creating output file");
        free(buffer);
        close(fd);
        exit(EXIT_FAILURE);
    }

    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        if (write(output_file, buffer, bytes_read) != bytes_read) {
            perror("Error writing to output file");
            free(buffer);
            close(fd);
            close(output_file);
            exit(EXIT_FAILURE);
        }
    }

    if (bytes_read < 0) {
        perror("Error reading from input file");
        free(buffer);
        close(fd);
        close(output_file);
        exit(EXIT_FAILURE);
    }

    free(buffer);
    close(fd);
    close(output_file);

    printf("File %s copied to %s successfully.\n", argv[1], argv[2]);

    return EXIT_SUCCESS;
}