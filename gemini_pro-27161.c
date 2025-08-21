//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BUFFER_SIZE 1024

typedef struct {
    uint32_t offset;
    uint32_t length;
} MetadataEntry;

int main() {
    // Open the file
    FILE *file = fopen("file.bin", "rb");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the file into a buffer
    char buffer[BUFFER_SIZE];
    size_t bytes_read = fread(buffer, 1, BUFFER_SIZE, file);
    if (bytes_read < 0) {
        perror("Error reading file");
        fclose(file);
        return EXIT_FAILURE;
    }

    // Parse the metadata
    MetadataEntry entries[BUFFER_SIZE];
    uint32_t num_entries = 0;
    uint32_t offset = 0;
    for (size_t i = 0; i < bytes_read; i++) {
        if (buffer[i] == '\n') {
            entries[num_entries].offset = offset;
            entries[num_entries].length = i - offset;
            num_entries++;
            offset = i + 1;
        }
    }

    // Print the metadata
    for (uint32_t i = 0; i < num_entries; i++) {
        printf("Entry %d: offset = %d, length = %d\n", i, entries[i].offset, entries[i].length);
    }

    // Close the file
    fclose(file);

    return EXIT_SUCCESS;
}