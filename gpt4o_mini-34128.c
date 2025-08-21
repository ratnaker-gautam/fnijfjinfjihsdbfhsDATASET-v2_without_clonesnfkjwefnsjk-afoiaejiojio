//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BLOCK_SIZE 512
#define FILE_NAME "recovered_data.bin"
#define MAX_ATTEMPTS 5

// Function to recover a file from a raw disk image
void recover_data(const char *disk_image, const char *output_file) {
    int fd_disk, fd_output;
    unsigned char buffer[BLOCK_SIZE];
    ssize_t bytes_read;
    int block_count = 0;

    // Open the disk image file for reading
    fd_disk = open(disk_image, O_RDONLY);
    if (fd_disk == -1) {
        perror("Failed to open disk image");
        return;
    }

    // Create/overwrite the output recovery file
    fd_output = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd_output == -1) {
        perror("Failed to create output file");
        close(fd_disk);
        return;
    }

    printf("Starting recovery from %s...\n", disk_image);

    // Read blocks from the disk image and write them to the output file
    while ((bytes_read = read(fd_disk, buffer, BLOCK_SIZE)) > 0) {
        write(fd_output, buffer, bytes_read);
        block_count++;
        if (block_count % 1000 == 0) {
            printf("Recovered %d blocks...\n", block_count);
        }
    }

    if (bytes_read == -1) {
        perror("Failed to read block");
    }

    printf("Recovery completed: %d blocks recovered into %s\n", block_count, output_file);

    // Clean up
    close(fd_output);
    close(fd_disk);
}

int main(int argc, char *argv[]) {
    int attempts = 0;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <disk_image_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Attempt recovery a defined number of times
    while (attempts < MAX_ATTEMPTS) {
        printf("Attempt %d to recover data...\n", attempts + 1);
        recover_data(argv[1], FILE_NAME);

        // Check if the recovery was successful
        if (access(FILE_NAME, F_OK) != -1) {
            printf("Data successfully recovered in %s!\n", FILE_NAME);
            break;
        } else {
            printf("Recovery failed. Retrying...\n");
            attempts++;
        }
    }

    if (attempts == MAX_ATTEMPTS) {
        fprintf(stderr, "Failed to recover data after %d attempts.\n", MAX_ATTEMPTS);
    }

    return 0;
}