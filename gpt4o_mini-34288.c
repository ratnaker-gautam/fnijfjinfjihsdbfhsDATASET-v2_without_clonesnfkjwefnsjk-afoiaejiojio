//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define BLOCK_SIZE 512
#define MAX_FILE_SIZE 10485760 // 10 MB
#define RECOVERY_FILE "recovered_data.bin"

void print_error(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void recover_data(const char *device, const char *output_file) {
    int fd = open(device, O_RDONLY);
    if (fd < 0) {
        print_error("Failed to open device for reading");
    }

    FILE *recovered_fp = fopen(output_file, "wb");
    if (recovered_fp == NULL) {
        print_error("Failed to open output file for writing");
    }

    unsigned char buffer[BLOCK_SIZE];
    ssize_t bytesRead;
    long totalBytesRead = 0;

    printf("Starting data recovery from %s...\n", device);
    
    while ((bytesRead = read(fd, buffer, BLOCK_SIZE)) > 0) {
        if (totalBytesRead + bytesRead > MAX_FILE_SIZE) {
            printf("Warning: File size exceeds maximum limit of 10 MB. Stopping recovery.\n");
            break;
        }
        fwrite(buffer, 1, bytesRead, recovered_fp);
        totalBytesRead += bytesRead;
    }

    if (bytesRead < 0) {
        print_error("Error reading from device");
    }

    printf("Data recovery finished. Total bytes recovered: %ld\n", totalBytesRead);
    
    fclose(recovered_fp);
    close(fd);
}

void display_usage(const char *program_name) {
    printf("Usage: %s <device> <output_file>\n", program_name);
    printf("Example: %s /dev/sda1 %s\n", program_name, RECOVERY_FILE);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *device = argv[1];
    const char *output_file = argv[2];

    recover_data(device, output_file);

    return EXIT_SUCCESS;
}