//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: accurate
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 1024
#define CHUNK_SIZE 512

void checksum_file(const char *filename) {
    FILE *file;
    uint8_t buffer[CHUNK_SIZE];
    uint32_t checksum = 0xFFFFFFFF;

    file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    size_t bytes_read;

    while ((bytes_read = fread(buffer, sizeof(uint8_t), CHUNK_SIZE, file)) > 0) {
        for (size_t i = 0; i < bytes_read; ++i) {
            checksum += buffer[i];
        }
    }

    fclose(file);

    printf("Checksum for file '%s': 0x%08x\n", filename, ~checksum & 0xFFFFFFFF);
}

void process_file(const char *filename) {
    printf("Processing file '%s'...\n", filename);
    checksum_file(filename);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    process_file(argv[1]);

    return EXIT_SUCCESS;
}

#ifdef TEST
int main(void) {
    static const char test_data[] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99,
        0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF,
    };

    uint32_t checksum = 0xFFFFFFFF;

    size_t data_length = sizeof(test_data);

    for (size_t i = 0; i < data_length; ++i) {
        checksum += test_data[i];
    }

    printf("Checksum for test data: 0x%08x\n", ~checksum & 0xFFFFFFFF);

    return EXIT_SUCCESS;
}
#endif