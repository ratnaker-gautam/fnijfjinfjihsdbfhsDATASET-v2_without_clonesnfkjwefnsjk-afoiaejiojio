//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define BLOCK_SIZE 512
#define MAX_DATA_RETRIES 5

// Function prototypes
void recover_data(const char *disk_image, const char *output_file);
int read_block(int fd, char *buffer, off_t offset);
void write_recovered_data(const char *output_file, const char *data, size_t size);

int main(int argc, char *argv[]) {
    // Check command-line arguments for disk image and output file
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <disk_image> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Artistic introduction
    printf("=== Data Recovery Tool ===\n");
    printf("In search of lost bytes, we venture into oblivion...\n\n");

    // Recover data from disk image
    recover_data(argv[1], argv[2]);

    // Farewell message
    printf("\n=== Recovery Completed ===\n");
    printf("May your lost data find its way back!\n");

    return EXIT_SUCCESS;
}

void recover_data(const char *disk_image, const char *output_file) {
    int fd = open(disk_image, O_RDONLY);
    if (fd < 0) {
        perror("Error opening disk image");
        exit(EXIT_FAILURE);
    }

    char buffer[BLOCK_SIZE];
    off_t current_offset = 0;
    size_t total_recovered = 0;

    // Create/ open the output file to write recovered data
    FILE *output_fd = fopen(output_file, "wb");
    if (!output_fd) {
        perror("Error creating output file");
        close(fd);
        exit(EXIT_FAILURE);
    }

    printf("Commencing recovery process...\n");

    // Infinite loop until we recover all data or reach EOF
    while (1) {
        if (read_block(fd, buffer, current_offset) == -1) {
            break; // Exit if EOF or read error occurs
        }

        // Simulate the “recovering” of lost data
        for (int retry = 0; retry < MAX_DATA_RETRIES; retry++) {
            if (fwrite(buffer, 1, BLOCK_SIZE, output_fd) == BLOCK_SIZE) {
                total_recovered += BLOCK_SIZE;
                break; // Successfully wrote the block
            } else {
                fprintf(stderr, "Retry %d: Write failure, trying again...\n", retry + 1);
            }
        }
        
        current_offset += BLOCK_SIZE;
    }

    printf("Total blocks recovered: %zu\n", total_recovered / BLOCK_SIZE);

    // Cleanup
    fclose(output_fd);
    close(fd);
}

int read_block(int fd, char *buffer, off_t offset) {
    if (lseek(fd, offset, SEEK_SET) < 0) {
        perror("Error seeking in disk image");
        return -1;
    }

    ssize_t bytes_read = read(fd, buffer, BLOCK_SIZE);
    if (bytes_read < 0) {
        perror("Error reading from disk image");
        return -1;
    }

    // If we read fewer bytes than expected and not EOF, it's a problem
    if (bytes_read < BLOCK_SIZE && bytes_read != 0) {
        fprintf(stderr, "Warning: Incomplete block read, bytes: %zd\n", bytes_read);
    }

    return (bytes_read == 0) ? -1 : 0; // Return -1 on EOF, 0 otherwise
}

void write_recovered_data(const char *output_file, const char *data, size_t size) {
    FILE *output_fd = fopen(output_file, "ab");
    if (!output_fd) {
        perror("Error opening output file for writing");
        return;
    }
    
    size_t written = fwrite(data, 1, size, output_fd);
    if (written != size) {
        fprintf(stderr, "Error writing all data to output file\n");
    }

    fclose(output_fd);
}