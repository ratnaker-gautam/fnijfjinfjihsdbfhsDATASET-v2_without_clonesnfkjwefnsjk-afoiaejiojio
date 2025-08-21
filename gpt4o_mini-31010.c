//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

// Define a buffer size for reading data blocks
#define BLOCK_SIZE 512

// Function to recover data from a given device
void recover_data(const char *device, const char *output_file) {
    int fd_device, fd_output;
    char buffer[BLOCK_SIZE];
    ssize_t bytes_read, bytes_written;

    // Open the device for reading
    fd_device = open(device, O_RDONLY);
    if (fd_device == -1) {
        perror("Error opening device");
        exit(EXIT_FAILURE);
    }

    // Create (or truncate) the output file for writing
    fd_output = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd_output == -1) {
        perror("Error opening output file");
        close(fd_device);
        exit(EXIT_FAILURE);
    }

    // Read the data in block-sized chunks and write it to the output file
    while ((bytes_read = read(fd_device, buffer, BLOCK_SIZE)) > 0) {
        // Write the read data to the output file
        bytes_written = write(fd_output, buffer, bytes_read);
        if (bytes_written != bytes_read) {
            perror("Error writing to output file");
            close(fd_device);
            close(fd_output);
            exit(EXIT_FAILURE);
        }
    }

    if (bytes_read == -1) {
        perror("Error reading from device");
    } else {
        printf("Data recovery completed successfully!\n");
    }

    // Close file descriptors
    close(fd_device);
    close(fd_output);
}

// Function to display help instructions
void display_help() {
    printf("Usage: recover_tool <device> <output_file>\n");
    printf("Example: recover_tool /dev/sdb recovered_data.img\n");
}

int main(int argc, char *argv[]) {
    // Check command-line arguments
    if (argc != 3) {
        display_help();
        return EXIT_FAILURE;
    }

    const char *device = argv[1];
    const char *output_file = argv[2];

    // Recover data from the specified device
    recover_data(device, output_file);

    return EXIT_SUCCESS;
}