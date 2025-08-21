//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

// Buffer size for reading data
#define BUFFER_SIZE 4096

// Function to recover deleted files
void recover_file(const char *dev_name, const char *output_file) {
    int dev_fd = open(dev_name, O_RDONLY);
    if (dev_fd < 0) {
        perror("Failed to open device");
        exit(EXIT_FAILURE);
    }

    int out_fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (out_fd < 0) {
        perror("Failed to open output file");
        close(dev_fd);
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    while ((bytes_read = read(dev_fd, buffer, BUFFER_SIZE)) > 0) {
        // Simple output of a read - can be enhanced to check for deleted segments
        write(out_fd, buffer, bytes_read);
    }

    if (bytes_read < 0) {
        perror("Error reading device");
    }

    close(dev_fd);
    close(out_fd);
}

// Function to display usage information
void display_usage(const char *prog_name) {
    printf("Usage: %s <device> <output_file>\n", prog_name);
    printf("Example: %s /dev/sda1 recovered_file.dat\n", prog_name);
}

int main(int argc, char *argv[]) {
    // Ensure proper usage
    if (argc != 3) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *device = argv[1];
    const char *output_file = argv[2];

    // Recover the file
    recover_file(device, output_file);
    
    printf("File recovery completed. Recovered data saved in %s\n", output_file);
    return EXIT_SUCCESS;
}