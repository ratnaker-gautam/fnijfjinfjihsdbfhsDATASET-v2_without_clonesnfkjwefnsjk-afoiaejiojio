//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

// Function to calculate checksum using XOR and bitwise NOT
unsigned int checksum(unsigned char *data, size_t length) {
    unsigned int sum = 0;
    for (size_t i = 0; i < length; i++) {
        sum ^= data[i];
    }
    sum = ~sum;
    return sum;
}

// Function to print the hexadecimal representation of a byte array
void print_hex(unsigned char *data, size_t length) {
    printf("[");
    for (size_t i = 0; i < length; i++) {
        printf("0x%02x%s", data[i], (i + 1 < length) ? "," : "]");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    // Open file in binary mode
    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        exit(1);
    }

    // Get file size
    struct stat file_stats;
    if (fstat(fd, &file_stats) == -1) {
        perror("Error getting file size");
        close(fd);
        exit(1);
    }

    // Allocate memory for the entire file
    unsigned char *file_data = malloc(file_stats.st_size);
    if (!file_data) {
        perror("Error allocating memory for file data");
        close(fd);
        exit(1);
    }

    // Read the entire file into memory
    ssize_t bytes_read = read(fd, file_data, file_stats.st_size);
    if (bytes_read != file_stats.st_size) {
        perror("Error reading file");
        free(file_data);
        close(fd);
        exit(1);
    }

    // Calculate checksum
    unsigned int checksum_value = checksum(file_data, file_stats.st_size);

    // Print file data and checksum in hexadecimal
    printf("File data: \n");
    print_hex(file_data, file_stats.st_size);
    printf("\nChecksum: 0x%08x\n", checksum_value);

    // Free memory and close file
    free(file_data);
    close(fd);

    return 0;
}