//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024

void print_usage(char *program_name) {
    printf("Usage: %s <device> <output_file>\n", program_name);
    printf("Example: %s /dev/sda1 recovered_data.txt\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        print_usage(argv[0]);
        return 1;
    }

    int device_fd = open(argv[1], O_RDONLY);
    if (device_fd == -1) {
        printf("Error: Could not open device %s\n", argv[1]);
        return 1;
    }

    int output_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (output_fd == -1) {
        printf("Error: Could not open output file %s\n", argv[2]);
        close(device_fd);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read = 0;
    while ((bytes_read = read(device_fd, buffer, BUFFER_SIZE)) > 0) {
        if (write(output_fd, buffer, bytes_read)!= bytes_read) {
            printf("Error: Could not write to output file\n");
            close(device_fd);
            close(output_fd);
            return 1;
        }
    }

    if (bytes_read == -1) {
        printf("Error: Could not read from device\n");
        close(device_fd);
        close(output_fd);
        return 1;
    }

    close(device_fd);
    close(output_fd);
    printf("Data recovery successful!\n");
    return 0;
}