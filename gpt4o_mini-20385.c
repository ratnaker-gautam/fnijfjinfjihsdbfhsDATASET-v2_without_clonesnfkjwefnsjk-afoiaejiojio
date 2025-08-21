//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024
#define MODULO 256

/* Function Prototypes */
unsigned char calculate_checksum(const char *data, size_t length);
void print_usage(const char *program_name);
void read_file(const char *file_name);
void cleanup_buffer(char *buffer);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    
    read_file(argv[1]);

    return EXIT_SUCCESS;
}

/* Function to calculate the checksum */
unsigned char calculate_checksum(const char *data, size_t length) {
    unsigned char checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += data[i]; // Add each byte to the checksum
    }
    return checksum % MODULO; // Return checksum value constrained by MODULO
}

/* Function to read the file and compute the checksum */
void read_file(const char *file_name) {
    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_BUFFER_SIZE];
    size_t total_bytes = 0;
    size_t read_bytes;

    printf("Reading file: %s\n", file_name);
    
    while ((read_bytes = fread(buffer + total_bytes, 1, MAX_BUFFER_SIZE - total_bytes, file)) > 0) {
        total_bytes += read_bytes;
        if (total_bytes >= MAX_BUFFER_SIZE) {
            break; // Avoid buffer overflow
        }
    }

    if (ferror(file)) {
        perror("Error reading file");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    fclose(file);
    
    unsigned char checksum = calculate_checksum(buffer, total_bytes);
    printf("Checksum of file '%s': %02X\n", file_name, checksum);
}

/* Function to print usage information */
void print_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <filename>\n", program_name);
}

/* Function to clean up the buffer if necessary (not used currently) */
void cleanup_buffer(char *buffer) {
    memset(buffer, 0, MAX_BUFFER_SIZE); // Clear the buffer
}