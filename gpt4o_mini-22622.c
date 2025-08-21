//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the checksum of a given buffer
unsigned char calculate_checksum(const char *buffer, size_t length) {
    unsigned char checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += buffer[i];  // Summing up byte values
    }
    return checksum;
}

// Function to read file and return its content and size
char *read_file(const char *filename, size_t *file_size) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    *file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *buffer = (char *)malloc(*file_size);
    if (!buffer) {
        perror("Unable to allocate memory");
        fclose(file);
        return NULL;
    }

    fread(buffer, 1, *file_size, file);
    fclose(file);
    return buffer;
}

// Function to write the checksum to an output file
void write_checksum_to_file(const char *filename, unsigned char checksum) {
    FILE *output_file = fopen(filename, "w");
    if (!output_file) {
        perror("Error opening output file");
        return;
    }
    fprintf(output_file, "Checksum: %02x\n", checksum);
    fclose(output_file);
}

// Main function to drive the program
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];
    size_t file_size;

    // Read the file and calculate checksum
    char *file_content = read_file(input_file, &file_size);
    if (!file_content) {
        return EXIT_FAILURE;
    }

    unsigned char checksum = calculate_checksum(file_content, file_size);
    free(file_content);  // Free the allocated memory

    // Write checksum to the specified output file
    write_checksum_to_file(output_file, checksum);

    printf("Checksum calculated: %02x\n", checksum);
    printf("Checksum written to %s\n", output_file);

    return EXIT_SUCCESS;
}