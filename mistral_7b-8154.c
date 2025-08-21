//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024
#define KEY 3

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    int input_fd = open(argv[1], O_RDONLY);
    if (input_fd < 0) {
        perror("Error opening input file");
        return 1;
    }

    int output_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (output_fd < 0) {
        perror("Error creating output file");
        close(input_fd);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    while ((bytes_read = read(input_fd, buffer, BUFFER_SIZE)) > 0) {
        for (int i = 0; i < bytes_read; ++i) {
            if (isalpha(buffer[i])) {
                if (islower(buffer[i])) {
                    buffer[i] = (char) (((int) buffer[i] + KEY - 'a') % 26 + 'a');
                } else {
                    buffer[i] = (char) (((int) buffer[i] + KEY - 'A') % 26 + 'A');
                }
            }
        }

        if (write(output_fd, buffer, bytes_read) != bytes_read) {
            perror("Error writing to output file");
            close(input_fd);
            close(output_fd);
            return 1;
        }
    }

    if (close(input_fd) < 0) {
        perror("Error closing input file");
        close(output_fd);
        return 1;
    }

    if (close(output_fd) < 0) {
        perror("Error closing output file");
        return 1;
    }

    printf("File encrypted successfully.\n");

    return 0;
}