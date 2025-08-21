//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 4096

// Function to recover data from a given device and write to the output file
void recover_data(const char *device_path, const char *output_file) {
    int fd_device = open(device_path, O_RDONLY);
    if (fd_device < 0) {
        perror("Error opening device");
        exit(EXIT_FAILURE);
    }

    int fd_output = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd_output < 0) {
        perror("Error opening output file");
        close(fd_device);
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    
    printf("Recovering data from %s...\n", device_path);
    
    while ((bytes_read = read(fd_device, buffer, BUFFER_SIZE)) > 0) {
        if (write(fd_output, buffer, bytes_read) != bytes_read) {
            perror("Error writing to output file");
            close(fd_device);
            close(fd_output);
            exit(EXIT_FAILURE);
        }
    }

    if (bytes_read < 0) {
        perror("Error reading from device");
    }

    printf("Data recovery completed. Output written to %s\n", output_file);
    
    close(fd_device);
    close(fd_output);
}

// Function to show usage of the program
void show_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <device> <output_file>\n", program_name);
    fprintf(stderr, "Example: %s /dev/sda1 recovered_data.img\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        show_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *device_path = argv[1];
    const char *output_file = argv[2];

    recover_data(device_path, output_file);

    return EXIT_SUCCESS;
}