//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the checksum using simple modulo operation
unsigned char calculate_checksum(const unsigned char *data, size_t length) {
    unsigned int sum = 0;

    for (size_t i = 0; i < length; i++) {
        sum += data[i];
    }
    
    return (unsigned char)(sum % 256); // Return checksum as a byte
}

// Function to read file data
unsigned char *read_file(const char *filename, size_t *out_length) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    *out_length = ftell(file);
    fseek(file, 0, SEEK_SET);

    unsigned char *data = (unsigned char *)malloc(*out_length);
    if (!data) {
        perror("Memory allocation failed");
        fclose(file);
        return NULL;
    }

    fread(data, 1, *out_length, file);
    fclose(file);
    
    return data;
}

// Function to display the result nicely
void display_result(const char *filename, unsigned char checksum) {
    printf("Checksum for file: %s\n", filename);
    printf("--------------------------\n");
    printf("Calculated Checksum: 0x%02X\n", checksum);
    printf("--------------------------\n");
}

// Main function to execute the checksum calculator
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *filename = argv[1];
    size_t length;
    
    unsigned char *file_data = read_file(filename, &length);
    if (file_data == NULL) {
        exit(EXIT_FAILURE);
    }

    unsigned char checksum = calculate_checksum(file_data, length);
    
    display_result(filename, checksum);
    
    free(file_data); // Free dynamically allocated memory
    return 0;
}