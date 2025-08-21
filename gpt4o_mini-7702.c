//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

uint32_t crc32(uint32_t crc, const void *buf, size_t size) {
    static uint32_t table[256];
    if (!table[1]) {
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t tmp = i;
            for (uint32_t j = 0; j < 8; j++) {
                if (tmp & 1) {
                    tmp = (tmp >> 1) ^ 0xEDB88320;
                } else {
                    tmp >>= 1;
                }
            }
            table[i] = tmp;
        }
    }
    crc = ~crc;
    const uint8_t *p = buf;
    for (size_t i = 0; i < size; i++) {
        crc = (crc >> 8) ^ table[(crc ^ p[i]) & 0xFF];
    }
    return ~crc;
}

uint32_t simple_sum(const char *filename) {
    uint32_t sum = 0;
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file for simple sum");
        return 0;
    }
    
    int byte;
    while ((byte = fgetc(file)) != EOF) {
        sum += byte;
    }
    fclose(file);
    return sum;
}

int calculate_checksums(const char *filename, uint32_t *crc_result, uint32_t *sum_result) {
    if (!filename || !crc_result || !sum_result) {
        fprintf(stderr, "Invalid parameters to calculate_checksums.\n");
        return -1;
    }

    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return -1;
    }

    // Read file into memory
    fseek(file, 0, SEEK_END);
    size_t filesize = ftell(file);
    fseek(file, 0, SEEK_SET);

    uint8_t *buffer = malloc(filesize);
    if (!buffer) {
        fclose(file);
        fprintf(stderr, "Memory allocation failed\n");
        return -1;
    }

    fread(buffer, 1, filesize, file);
    fclose(file);

    // Calculate checksums
    *crc_result = crc32(0, buffer, filesize);
    *sum_result = simple_sum(filename);

    free(buffer);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    uint32_t crc_result = 0;
    uint32_t sum_result = 0;

    int status = calculate_checksums(argv[1], &crc_result, &sum_result);
    if (status != 0) {
        return EXIT_FAILURE;
    }

    printf("Checksum Results for %s:\n", argv[1]);
    printf("CRC32 Checksum: %08X\n", crc_result);
    printf("Simple Byte Sum: %u\n", sum_result);

    return EXIT_SUCCESS;
}