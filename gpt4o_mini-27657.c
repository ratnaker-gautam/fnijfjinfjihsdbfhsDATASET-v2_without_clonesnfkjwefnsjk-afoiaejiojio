//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define BLOCK_SIZE 512
#define MAGIC_NUMBER 0x12345678 // Dummy magic number for demonstration
#define DATA_SAVE_PATH "recovered_data.bin"

// Structure to hold the recoverable data
typedef struct {
    int magic_number; // Magic number to identify our data
    char data[BLOCK_SIZE - sizeof(int)]; // Space for data, minus the size of the magic number
} DataBlock;

// Function prototypes
void recover_data(const char *device);
void save_data(const DataBlock *block);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        return EXIT_FAILURE;
    }

    recover_data(argv[1]);
    return EXIT_SUCCESS;
}

// Function to recover data from a device
void recover_data(const char *device) {
    int fd = open(device, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open device");
        exit(EXIT_FAILURE);
    }

    DataBlock block;
    ssize_t read_bytes;
    int total_recovered = 0;

    while ((read_bytes = read(fd, &block, BLOCK_SIZE)) > 0) {
        if (read_bytes != BLOCK_SIZE) {
            fprintf(stderr, "Warning: Read less than block size at byte offset %ld\n", lseek(fd, 0, SEEK_CUR));
            continue;
        }

        if (block.magic_number == MAGIC_NUMBER) {
            total_recovered++;
            save_data(&block);
        }
    }

    if (read_bytes < 0) {
        perror("Failed to read device");
    }

    close(fd);
    printf("Total recoverable data blocks: %d\n", total_recovered);
}

// Function to save a recovered data block to a file
void save_data(const DataBlock *block) {
    static FILE *file = NULL;

    if (file == NULL) {
        file = fopen(DATA_SAVE_PATH, "ab");
        if (file == NULL) {
            perror("Failed to open output file");
            exit(EXIT_FAILURE);
        }
    }

    if (fwrite(block->data, sizeof(char), sizeof(block->data), file) != sizeof(block->data)) {
        fprintf(stderr, "Error writing to output file: %s\n", strerror(errno));
    }
}

// The following code builds the recovery tool functionality; the above functions encapsulated 
// data recovery and saving logic. Adjust the magic number and sizes as necessary for your
// particular data structure and recovery methodology.