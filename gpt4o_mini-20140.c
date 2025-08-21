//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Function to calculate the checksum
uint32_t calculate_checksum(const char *data, size_t length) {
    uint32_t checksum = 0;
    
    for (size_t i = 0; i < length; i++) {
        checksum += (uint32_t)data[i]; // Add each byte to the checksum
    }

    // Return the inverted checksum for better uniqueness
    return ~checksum;
}

// Function to display the checksum
void display_checksum(const char *filename, uint32_t checksum) {
    printf("Checksum for file '%s' is: %08X\n", filename, checksum);
}

// Function to read the contents of a file
char* read_file_contents(const char *filename, size_t *length) {
    FILE *file = fopen(filename, "rb");
    
    if (!file) {
        perror("Failed to open file");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    *length = ftell(file);
    rewind(file);

    char *buffer = (char *)malloc(*length);
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed\n");
        fclose(file);
        return NULL;
    }

    fread(buffer, 1, *length, file);
    fclose(file);

    return buffer;
}

// Function to free allocated memory safely
void safe_free(void **ptr) {
    if (ptr && *ptr) {
        free(*ptr);
        *ptr = NULL;
    }
}

// Main function to drive the program
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    size_t length;

    // Read file contents
    char *data = read_file_contents(filename, &length);
    if (!data) {
        return EXIT_FAILURE;
    }

    // Calculate checksum
    uint32_t checksum = calculate_checksum(data, length);
    
    // Display the checksum
    display_checksum(filename, checksum);

    // Clean up
    safe_free((void **)&data);
    
    return EXIT_SUCCESS;
}