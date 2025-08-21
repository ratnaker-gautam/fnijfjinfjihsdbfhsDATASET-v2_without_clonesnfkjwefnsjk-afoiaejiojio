//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

// Function to calculate checksum of a string
unsigned long calculate_checksum(const char* data) {
    unsigned long checksum = 0;
    while (*data) {
        checksum += (unsigned char)(*data);
        data++;
    }
    return checksum;
}

// Function to read data from a file
char* read_file(const char* file_path) {
    FILE* file = fopen(file_path, "rb");
    if (!file) {
        perror("Error opening file");
        return NULL;
    }
    
    char* buffer = malloc(BUFFER_SIZE);
    if (!buffer) {
        perror("Error allocating memory");
        fclose(file);
        return NULL;
    }
    
    size_t bytes_read = fread(buffer, sizeof(char), BUFFER_SIZE - 1, file);
    buffer[bytes_read] = '\0'; // Null-terminate the string
    fclose(file);
    
    return buffer;
}

// Function to save checksum to a file
void save_checksum(const char* file_path, unsigned long checksum) {
    FILE* file = fopen(file_path, "w");
    if (!file) {
        perror("Error opening file for writing");
        return;
    }
    fprintf(file, "Checksum: %lu\n", checksum);
    fclose(file);
}

// Function to display the usage of the program
void display_usage(const char* program_name) {
    printf("Usage: %s <input_file> <output_file>\n", program_name);
    printf("Calculates the checksum of the input file and saves it to the output file.\n");
}

// Main function
int main(int argc, char* argv[]) {
    if (argc != 3) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }
    
    const char* input_file = argv[1];
    const char* output_file = argv[2];

    // Read data from input file
    char* data = read_file(input_file);
    if (!data) {
        return EXIT_FAILURE;
    }

    // Calculate checksum of the data
    unsigned long checksum = calculate_checksum(data);
    
    // Save checksum to output file
    save_checksum(output_file, checksum);
    
    // Clean up
    free(data);
    
    printf("Checksum calculation completed successfully.\n");
    printf("Checksum: %lu\n", checksum);
    
    return EXIT_SUCCESS;
}