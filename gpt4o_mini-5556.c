//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

// Function to calculate checksum
uint32_t calculate_checksum(const char* data, size_t length) {
    uint32_t checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += (uint32_t)data[i];
    }
    return checksum;
}

// Function to print usage instructions
void print_usage(const char* program_name) {
    printf("Usage: %s <filename>\n", program_name);
}

// Function to read file content into a buffer
char* read_file(const char* filename, size_t* length) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    *length = ftell(file);
    rewind(file);

    char* buffer = (char*)malloc(*length);
    if (!buffer) {
        perror("Error allocating memory");
        fclose(file);
        return NULL;
    }

    fread(buffer, 1, *length, file);
    fclose(file);
    return buffer;
}

// Function to visualize the checksum process
void visualize_checksum_calculation(const char* data, size_t length) {
    printf("Calculating checksum for:\n");
    for (size_t i = 0; i < length; i++) {
        printf("Byte %zu: 0x%02X\n", i, (unsigned char)data[i]);
    }
    printf("Checksum calculation in progress...\n");
}

// Main function
int main(int argc, char* argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    size_t length;
    char* data = read_file(argv[1], &length);
    if (!data) {
        return EXIT_FAILURE;
    }

    visualize_checksum_calculation(data, length);

    uint32_t checksum = calculate_checksum(data, length);
    printf("Final checksum: 0x%08X\n", checksum);

    free(data);

    return EXIT_SUCCESS;
}