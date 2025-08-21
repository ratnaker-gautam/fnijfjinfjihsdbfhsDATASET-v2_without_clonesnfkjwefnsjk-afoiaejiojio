//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void generate_checksum(unsigned char *buffer, size_t size, unsigned char *checksum) {
    unsigned char sum = 0;
    for (size_t i = 0; i < size; i++) {
        sum += buffer[i];
    }
    *checksum = sum;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        fprintf(stderr, "Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }

    fseek(file, 0, SEEK_END);
    size_t size = ftell(file);
    fseek(file, 0, SEEK_SET);

    unsigned char *buffer = malloc(size);
    if (!buffer) {
        fprintf(stderr, "Error: Could not allocate memory\n");
        fclose(file);
        return 1;
    }

    size_t bytes_read = fread(buffer, 1, size, file);
    if (bytes_read!= size) {
        fprintf(stderr, "Error: Could not read entire file\n");
        free(buffer);
        fclose(file);
        return 1;
    }

    unsigned char checksum[2];
    generate_checksum(buffer, size, checksum);

    printf("File: %s\n", argv[1]);
    printf("Size: %zu bytes\n", size);
    printf("Checksum: %02X%02X\n", checksum[0], checksum[1]);

    free(buffer);
    fclose(file);
    return 0;
}