//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

// Function to calculate checksum using XOR
unsigned char calculate_checksum(const char *data) {
    unsigned char checksum = 0;
    while (*data) {
        checksum ^= *data++;
    }
    return checksum;
}

// Function to read a file and return its contents
char *read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return NULL;
    }
    
    char *buffer = malloc(MAX_BUFFER_SIZE);
    if (buffer == NULL) {
        fclose(file);
        fprintf(stderr, "Memory allocation error\n");
        return NULL;
    }

    size_t bytesRead = fread(buffer, sizeof(char), MAX_BUFFER_SIZE - 1, file);
    buffer[bytesRead] = '\0'; // Null-terminating the buffer
    fclose(file);
    
    return buffer;
}

// Function to write checksum to a file
void write_checksum_to_file(const char *filename, unsigned char checksum) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for writing\n", filename);
        return;
    }
    
    fprintf(file, "Checksum: %02X\n", checksum);
    fclose(file);
}

// Function to display help
void display_help() {
    printf("Checksum Calculator\n");
    printf("Usage:\n");
    printf("    checksum_calculator <input_file> <output_file>\n");
    printf("Calculates the checksum of the contents of <input_file> and writes it to <output_file>.\n");
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        display_help();
        return EXIT_FAILURE;
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];
    
    char *file_content = read_file(input_file);
    if (file_content == NULL) {
        return EXIT_FAILURE;
    }

    unsigned char checksum = calculate_checksum(file_content);
    write_checksum_to_file(output_file, checksum);

    free(file_content); // Free the allocated memory
    printf("Checksum calculated and written to %s\n", output_file);
    
    return EXIT_SUCCESS;
}