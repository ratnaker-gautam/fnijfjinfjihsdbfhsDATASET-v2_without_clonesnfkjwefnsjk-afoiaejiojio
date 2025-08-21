//MISTRAL-7B DATASET v1.0 Category: Error handling ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_LINE_LENGTH 1024
#define BUFFER_SIZE 4096

void handle_error(const char *msg, int status) {
    char err_msg[MAX_LINE_LENGTH];
    strerror_r(status, err_msg, sizeof(err_msg));
    fprintf(stderr, "%s: %s\n", msg, err_msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char **argv) {
    int opt;
    const char *input_file = NULL;
    const char *output_file = NULL;

    while ((opt = getopt(argc, argv, "i:o:")) != -1) {
        switch (opt) {
            case 'i':
                input_file = optarg;
                break;
            case 'o':
                output_file = optarg;
                break;
            case '?':
                handle_error("Invalid option: -%c", optopt);
                break;
            default:
                handle_error("Unknown error", 0);
        }
    }

    if (!input_file || !output_file) {
        handle_error("Both input and output files are required", 0);
    }

    int input_fd = open(input_file, O_RDONLY);
    if (input_fd == -1) {
        handle_error("Failed to open input file: %s", input_file);
    }

    int output_fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (output_fd == -1) {
        handle_error("Failed to open output file: %s", output_file);
    }

    ssize_t bytes_read;
    char buffer[BUFFER_SIZE];

    while ((bytes_read = read(input_fd, buffer, BUFFER_SIZE)) > 0) {
        if (write(output_fd, buffer, bytes_read) != bytes_read) {
            handle_error("Error writing to output file", errno);
        }
    }

    if (bytes_read == -1) {
        handle_error("Error reading from input file", errno);
    }

    close(input_fd);
    close(output_fd);

    printf("File processing completed successfully.\n");

    return EXIT_SUCCESS;
}