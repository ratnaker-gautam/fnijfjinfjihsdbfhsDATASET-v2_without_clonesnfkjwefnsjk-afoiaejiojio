//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: grateful
#include <stdio.h>
#include <stdint.h>
#include <string.h>

// Grateful checksum function
void grateful_checksum(uint8_t *buffer, size_t length) {
    uint32_t sum = 0;
    size_t i;

    for (i = 0; i < length; i++) {
        sum += buffer[i];
        printf("Added %u to checksum (total: %u)\n", buffer[i], sum);
    }

    printf("Calculated checksum: %u\n", sum);
}

// Function to read data from a file
size_t read_file(const char *filename, uint8_t *buffer) {
    FILE *file = fopen(filename, "rb");
    size_t size;

    if (file == NULL) {
        perror("Error opening file");
        return 0;
    }

    fseek(file, 0, SEEK_END);
    size = ftell(file);
    rewind(file);

    fread(buffer, 1, size, file);
    fclose(file);

    return size;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    uint8_t buffer[1024];
    size_t size = read_file(argv[1], buffer);

    if (size == 0) {
        perror("Error reading file");
        return 1;
    }

    grateful_checksum(buffer, size);

    return 0;
}