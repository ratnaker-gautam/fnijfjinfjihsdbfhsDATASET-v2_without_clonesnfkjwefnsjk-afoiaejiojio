//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: decentralized
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the Fletcher's checksum
void fletcher16(const uint8_t *data, size_t length, uint8_t *sum1, uint8_t *sum2) {
    *sum1 = 0;
    *sum2 = 0;
    
    for (size_t index = 0; index < length; ++index) {
        *sum1 += data[index];
        *sum2 += *sum1; 
    }
    
    *sum1 = *sum1 % 255; 
    *sum2 = *sum2 % 255; 
}

// Function to read file contents
uint8_t* read_file(const char *filename, size_t *length) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Could not open file for reading");
        exit(EXIT_FAILURE);
    }

    fseek(file, 0, SEEK_END);
    *length = ftell(file);
    rewind(file);

    uint8_t *buffer = (uint8_t *)malloc(*length);
    if (buffer == NULL) {
        perror("Could not allocate memory");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    fread(buffer, 1, *length, file);
    fclose(file);
    
    return buffer;
}

// Function to calculate and print the checksum
void calculate_and_print_checksum(const char *filename) {
    size_t length;
    uint8_t *data = read_file(filename, &length);
    
    uint8_t sum1, sum2;
    fletcher16(data, length, &sum1, &sum2);
    
    printf("Checksum for file '%s': %02X%02X\n", filename, sum1, sum2);
    
    free(data);
}

// Main program
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *filename = argv[1];
    calculate_and_print_checksum(filename);

    return 0;
}