//Falcon-180B DATASET v1.0 Category: Error handling ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_SIZE 1024

// Function to handle errors
void handle_error(const char* message) {
    perror(message);
    exit(1);
}

// Function to read a file into a buffer
int read_file(const char* filename, char* buffer) {
    int file_descriptor = open(filename, O_RDONLY);

    if (file_descriptor == -1) {
        handle_error("Error opening file");
    }

    int bytes_read = read(file_descriptor, buffer, MAX_SIZE);

    if (bytes_read == -1) {
        handle_error("Error reading file");
    }

    close(file_descriptor);

    return bytes_read;
}

// Function to write a buffer to a file
int write_file(const char* filename, const char* buffer, int buffer_size) {
    int file_descriptor = open(filename, O_WRONLY | O_CREAT, 0644);

    if (file_descriptor == -1) {
        handle_error("Error opening file");
    }

    int bytes_written = write(file_descriptor, buffer, buffer_size);

    if (bytes_written == -1) {
        handle_error("Error writing file");
    }

    close(file_descriptor);

    return bytes_written;
}

int main() {
    // Read input file
    char input_buffer[MAX_SIZE];
    int input_bytes_read = read_file("input.txt", input_buffer);

    // Process input data
    char output_buffer[MAX_SIZE];
    int output_bytes_written = sprintf(output_buffer, "Processed %d bytes of input data\n", input_bytes_read);

    // Write output to file
    write_file("output.txt", output_buffer, output_bytes_written);

    return 0;
}