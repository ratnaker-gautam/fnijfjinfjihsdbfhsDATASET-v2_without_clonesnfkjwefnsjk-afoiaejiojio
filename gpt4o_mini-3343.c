//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BLOCK_SIZE 512
#define MAX_FILENAME 256

// Function to check if the file exists
int file_exists(const char *filename) {
    struct stat buffer;
    return (stat(filename, &buffer) == 0);
}

// Function to recover the data from a specified disk
void recover_data(const char *device, const char *output_filename) {
    int fd = open(device, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open device");
        exit(EXIT_FAILURE);
    }

    FILE *output_file = fopen(output_filename, "wb");
    if (!output_file) {
        perror("Failed to create output file");
        close(fd);
        exit(EXIT_FAILURE);
    }

    char buffer[BLOCK_SIZE];
    size_t bytes_read;
    unsigned long total_bytes = 0;

    while ((bytes_read = read(fd, buffer, BLOCK_SIZE)) > 0) {
        // Simple heuristic to determine if we might have valid data
        if (memchr(buffer, 0, bytes_read) == NULL) {
            fwrite(buffer, 1, bytes_read, output_file);
            total_bytes += bytes_read;
        }
    }

    close(fd);
    fclose(output_file);
    printf("Recovered %lu bytes from %s to %s\n", total_bytes, device, output_filename);
}

// Function to display usage information
void display_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <device> <output_file>\n", program_name);
    fprintf(stderr, "Example: %s /dev/sda1 recovered_data.bin\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        display_usage(argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *device = argv[1];
    const char *output_file = argv[2];

    if (!file_exists(device)) {
        fprintf(stderr, "Error: Device %s does not exist.\n", device);
        exit(EXIT_FAILURE);
    }

    recover_data(device, output_file);

    return EXIT_SUCCESS;
}