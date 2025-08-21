//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024
#define POLYNOMIAL 0xEDB88320

// Function to calculate the checksum of a given buffer
unsigned long checksum(const unsigned char *data, size_t length) {
    unsigned long crc = 0xFFFFFFFF;
    for (size_t i = 0; i < length; i++) {
        crc ^= data[i];
        for (int j = 0; j < 8; j++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ POLYNOMIAL;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc ^ 0xFFFFFFFF;
}

// Function to read content from a file
void read_file(const char *filename, unsigned char *buffer, size_t *length) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    *length = fread(buffer, sizeof(unsigned char), BUFFER_SIZE, file);
    if (ferror(file)) {
        fclose(file);
        perror("Error reading file");
        exit(EXIT_FAILURE);
    }
    
    fclose(file);
}

// Function to write the checksum result to a file
void write_checksum(const char *filename, unsigned long checksum_value) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Failed to open file for writing");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "Checksum: 0x%lX\n", checksum_value);
    fclose(file);
}

// Main program execution
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    unsigned char buffer[BUFFER_SIZE];
    size_t length;

    // Read the file and compute checksum
    read_file(argv[1], buffer, &length);
    unsigned long result_checksum = checksum(buffer, length);
    
    printf("File: %s\n", argv[1]);
    printf("Checksum: 0x%lX\n", result_checksum);
    
    // Write checksum to an output file
    char output_filename[256];
    snprintf(output_filename, sizeof(output_filename), "%s.checksum", argv[1]);
    write_checksum(output_filename, result_checksum);
    
    printf("Checksum value written to: %s\n", output_filename);
    
    return EXIT_SUCCESS;
}