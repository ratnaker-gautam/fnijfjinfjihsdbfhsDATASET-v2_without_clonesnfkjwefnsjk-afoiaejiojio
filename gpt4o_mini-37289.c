//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define BLOCK_SIZE 512
#define FILE_NAME "data_recovery.txt"

void print_usage() {
    printf("Usage: data_recovery_tool <disk_image> <output_file>\n");
    printf("Example: data_recovery_tool /dev/sda data_recovered.txt\n");
}

void recover_data(const char *disk_image, const char *output_file) {
    int disk_fd = open(disk_image, O_RDONLY);
    if (disk_fd < 0) {
        perror("Failed to open disk image");
        exit(EXIT_FAILURE);
    }

    int output_fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (output_fd < 0) {
        perror("Failed to create output file");
        close(disk_fd);
        exit(EXIT_FAILURE);
    }

    unsigned char buffer[BLOCK_SIZE];
    ssize_t bytes_read, bytes_written;
    int block_count = 0;

    printf("Starting data recovery...\n");

    while ((bytes_read = read(disk_fd, buffer, BLOCK_SIZE)) > 0) {
        // Assumption: Let's say we are interested in non-zero blocks only
        if (memchr(buffer, 0, bytes_read) != buffer) {
            bytes_written = write(output_fd, buffer, bytes_read);
            if (bytes_written < 0) {
                perror("Failed to write to output file");
                close(disk_fd);
                close(output_fd);
                exit(EXIT_FAILURE);
            }
            block_count++;
            printf("Recovered block %d\n", block_count);
        }
    }

    if (bytes_read < 0) {
        perror("Error reading disk image");
    }

    printf("Data recovery complete. %d blocks recovered.\n", block_count);
    
    close(disk_fd);
    close(output_fd);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage();
        return EXIT_FAILURE;
    }

    const char *disk_image = argv[1];
    const char *output_file = argv[2];

    recover_data(disk_image, output_file);
    
    return EXIT_SUCCESS;
}