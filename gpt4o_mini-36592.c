//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 4096
#define MAX_FILENAME_LEN 256

void print_error(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void recover_data(const char *file_path) {
    int input_fd = open(file_path, O_RDONLY);
    if (input_fd < 0) {
        print_error("Failed to open the file for reading");
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    char recovery_file[MAX_FILENAME_LEN];

    // Create a recovery file name
    snprintf(recovery_file, sizeof(recovery_file), "recovery_%s", file_path);

    // Create a destination file to store recovered data
    int output_fd = open(recovery_file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (output_fd < 0) {
        close(input_fd);
        print_error("Failed to create recovery file");
    }

    printf("Recovering data from %s to %s...\n", file_path, recovery_file);

    // Read data in chunks and write to the recovery file
    while ((bytes_read = read(input_fd, buffer, BUFFER_SIZE)) > 0) {
        if (write(output_fd, buffer, bytes_read) != bytes_read) {
            print_error("Error writing to recovery file");
        }
    }

    if (bytes_read < 0) {
        print_error("Error reading from input file");
    }

    printf("Data recovery completed successfully!\n");

    // Close file descriptors
    close(input_fd);
    close(output_fd);
}

void list_files() {
    printf("Available files in the current directory:\n");
    system("ls -1");
}

int main() {
    char input_file[MAX_FILENAME_LEN];

    printf("Welcome to the C Data Recovery Tool!\n");
    list_files();

    // User input for the file to recover
    printf("Please enter the name of the file to recover: ");
    if (fgets(input_file, sizeof(input_file), stdin) == NULL) {
        print_error("Error reading input");
    }

    // Remove the newline character from the input
    input_file[strcspn(input_file, "\n")] = '\0';

    recover_data(input_file);

    return 0;
}