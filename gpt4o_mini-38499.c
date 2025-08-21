//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define MAX_FILE_SIZE 1048576 // 1 MB

// Function to calculate checksum
unsigned long calculate_checksum(const unsigned char *buffer, size_t length) {
    unsigned long checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += buffer[i];
    }
    return checksum;
}

// Function to read the file into a buffer
size_t read_file_to_buffer(const char *filename, unsigned char *buffer, size_t max_size) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Unable to open file");
        return 0;
    }

    size_t bytes_read = fread(buffer, 1, max_size, file);
    fclose(file);
    return bytes_read;
}

int main(int argc, char *argv[]) {
    // Check command-line arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    const char *filename = argv[1];
    unsigned char buffer[MAX_FILE_SIZE];
    
    // Read the file
    size_t file_size = read_file_to_buffer(filename, buffer, sizeof(buffer));
    if (file_size == 0) {
        fprintf(stderr, "Failed to read the file or the file is empty.\n");
        return EXIT_FAILURE;
    }

    // Calculate checksum
    unsigned long checksum = calculate_checksum(buffer, file_size);
    
    // Display the result
    printf("Checksum for file '%s': %lu\n", filename, checksum);
    
    return EXIT_SUCCESS;
}