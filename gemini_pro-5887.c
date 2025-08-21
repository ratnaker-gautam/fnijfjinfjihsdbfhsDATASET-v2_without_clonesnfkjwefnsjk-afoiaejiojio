//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: immersive
#include <stdio.h>
#include <stdint.h>

#define CHUNK_SIZE 1024

typedef uint32_t checksum_t;

checksum_t calculate_checksum(const void *data, size_t size) {
    checksum_t checksum = 0;
    const uint8_t *bytes = data;

    for (size_t i = 0; i < size; i++) {
        checksum += bytes[i];
    }

    return checksum;
}

void print_checksum(checksum_t checksum) {
    printf("Checksum: %08x\n", checksum);
}

int main() {
    // Read the input file into a buffer.
    FILE *file = fopen("input.txt", "rb");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    uint8_t *buffer = malloc(file_size);
    if (buffer == NULL) {
        perror("malloc");
        fclose(file);
        return 1;
    }

    fread(buffer, file_size, 1, file);
    fclose(file);

    // Calculate the checksum of the input buffer.
    checksum_t checksum = calculate_checksum(buffer, file_size);

    // Print the checksum.
    print_checksum(checksum);

    // Free the input buffer.
    free(buffer);

    return 0;
}