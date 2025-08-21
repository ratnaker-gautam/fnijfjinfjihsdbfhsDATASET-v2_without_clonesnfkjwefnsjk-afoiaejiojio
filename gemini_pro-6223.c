//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: recursive
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

#define BUFFER_SIZE 4096

int encrypt(const char *input_file_name, const char *output_file_name, const char *key) {
    int input_file_descriptor, output_file_descriptor;
    char buffer[BUFFER_SIZE];
    int bytes_read, bytes_written;

    // Open input file
    input_file_descriptor = open(input_file_name, O_RDONLY);
    if (input_file_descriptor == -1) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    // Create and open output file
    output_file_descriptor = open(output_file_name, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
    if (output_file_descriptor == -1) {
        perror("Error creating and opening output file");
        close(input_file_descriptor);
        return EXIT_FAILURE;
    }

    // Encrypt and write file contents
    while ((bytes_read = read(input_file_descriptor, buffer, BUFFER_SIZE)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            buffer[i] ^= key[i % strlen(key)];
        }
        bytes_written = write(output_file_descriptor, buffer, bytes_read);
        if (bytes_written != bytes_read) {
            perror("Error writing to output file");
            close(input_file_descriptor);
            close(output_file_descriptor);
            return EXIT_FAILURE;
        }
    }

    if (bytes_read == -1) {
        perror("Error reading from input file");
        close(input_file_descriptor);
        close(output_file_descriptor);
        return EXIT_FAILURE;
    }

    // Close files
    close(input_file_descriptor);
    close(output_file_descriptor);

    return EXIT_SUCCESS;
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input_file_name> <output_file_name> <key>\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (encrypt(argv[1], argv[2], argv[3]) == EXIT_FAILURE) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}