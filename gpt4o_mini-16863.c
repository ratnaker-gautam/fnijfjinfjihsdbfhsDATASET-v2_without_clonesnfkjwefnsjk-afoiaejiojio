//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024

void display_usage() {
    printf("Usage: ./data_recovery_tool <disk_image_file> <output_file>\n");
}

void recover_data(const char *disk_image, const char *output_file) {
    int input_fd = open(disk_image, O_RDONLY);
    if (input_fd == -1) {
        perror("Error opening disk image");
        exit(EXIT_FAILURE);
    }

    int output_fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (output_fd == -1) {
        perror("Error opening output file");
        close(input_fd);
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read, bytes_written;
    long total_bytes_recovered = 0;

    while ((bytes_read = read(input_fd, buffer, BUFFER_SIZE)) > 0) {
        bytes_written = write(output_fd, buffer, bytes_read);
        if (bytes_written != bytes_read) {
            perror("Error writing to output file");
            close(input_fd);
            close(output_fd);
            exit(EXIT_FAILURE);
        }
        total_bytes_recovered += bytes_written;
    }

    if (bytes_read == -1) {
        perror("Error reading from disk image");
    }

    printf("Total bytes recovered: %ld\n", total_bytes_recovered);

    close(input_fd);
    close(output_fd);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        display_usage();
        return EXIT_FAILURE;
    }

    const char *disk_image = argv[1];
    const char *output_file = argv[2];

    recover_data(disk_image, output_file);

    return EXIT_SUCCESS;
}