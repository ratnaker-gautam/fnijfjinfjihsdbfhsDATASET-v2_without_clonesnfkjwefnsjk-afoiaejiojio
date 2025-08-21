//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

// Define a buffer size
#define BUFFER_SIZE 4096

// Function to recover data from a corrupted file
void recover_data(const char *source_file, const char *recovery_file) {
    int src_fd = open(source_file, O_RDONLY);
    if (src_fd < 0) {
        perror("Error opening source file");
        return;
    }

    int dest_fd = open(recovery_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest_fd < 0) {
        perror("Error opening recovery file");
        close(src_fd);
        return;
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read, bytes_written;

    // Loop to read from source and write to recovery file
    while ((bytes_read = read(src_fd, buffer, BUFFER_SIZE)) > 0) {
        bytes_written = write(dest_fd, buffer, bytes_read);
        if (bytes_written != bytes_read) {
            perror("Error writing to recovery file");
            close(src_fd);
            close(dest_fd);
            return;
        }
    }

    if (bytes_read < 0) {
        perror("Error reading from source file");
    }

    close(src_fd);
    close(dest_fd);
    printf("Data recovery completed successfully!\n");
}

// Function to display the usage of the program
void display_usage() {
    printf("Usage: recover <source_file> <recovery_file>\n");
}

int main(int argc, char *argv[]) {
    // Checking if the required arguments are provided
    if (argc != 3) {
        display_usage();
        return EXIT_FAILURE;
    }

    const char *source_file = argv[1];
    const char *recovery_file = argv[2];
    
    // Confirming the recovery action
    printf("Are you sure you want to recover data from '%s' to '%s'? (y/n): ", source_file, recovery_file);
    char confirmation = getchar();
    if (confirmation != 'y' && confirmation != 'Y') {
        printf("Recovery canceled.\n");
        return EXIT_SUCCESS;
    }

    // Invoke recovery process
    recover_data(source_file, recovery_file);

    return EXIT_SUCCESS;
}