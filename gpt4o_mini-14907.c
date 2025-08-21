//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024

// Function to calculate the checksum using the XOR method
unsigned char calculate_checksum(const char *data, size_t length) {
    unsigned char checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum ^= data[i];  // XOR each byte
    }
    return checksum; 
}

// Function to read data from a file
char* read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("File opening failed");
        return NULL;
    }

    char *buffer = malloc(MAX_INPUT_SIZE);
    if (!buffer) {
        perror("Memory allocation failed");
        fclose(file);
        return NULL;
    }

    size_t bytesRead = fread(buffer, sizeof(char), MAX_INPUT_SIZE - 1, file);
    buffer[bytesRead] = '\0';  // Null-terminate the string

    fclose(file);
    return buffer;
}

// Function to write data and checksum to a file
void write_checksum_to_file(const char *filename, const char *data, unsigned char checksum) {
    FILE *file = fopen(filename, "a");
    if (!file) {
        perror("File opening failed");
        return;
    }

    fprintf(file, "Data:\n%s\n", data);
    fprintf(file, "Checksum: 0x%02X\n", checksum);

    fclose(file);
}

// Function to display help information
void display_help() {
    printf("Checksum Calculator Usage:\n");
    printf("  ./checksum_calculator <input_file> <output_file>\n");
    printf("  This program computes the checksum of the specified input file and saves the result to the output file.\n");
}

// Main function to handle command line arguments and workflow
int main(int argc, char **argv) {
    if (argc != 3) {
        display_help();
        return EXIT_FAILURE;
    }

    const char *input_filename = argv[1];
    const char *output_filename = argv[2];

    // Read input data from file
    char *input_data = read_file(input_filename);
    if (input_data == NULL) {
        return EXIT_FAILURE;
    }

    // Calculate checksum
    size_t data_length = strlen(input_data);
    unsigned char checksum = calculate_checksum(input_data, data_length);
    
    // Write data and checksum to output file
    write_checksum_to_file(output_filename, input_data, checksum);

    // Cleanup
    free(input_data);
    printf("Checksum calculation completed. Results written to %s\n", output_filename);
    return EXIT_SUCCESS;
}