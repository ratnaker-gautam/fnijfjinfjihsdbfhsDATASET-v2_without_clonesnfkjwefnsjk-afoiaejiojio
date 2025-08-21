//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: protected
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// Function prototypes
uint32_t calculate_checksum_addition(const uint8_t *data, size_t length);
uint32_t calculate_checksum_xor(const uint8_t *data, size_t length);
uint32_t calculate_checksum_crc32(const uint8_t *data, size_t length);
void print_usage(const char *program_name);
int read_file(const char *filename, uint8_t **buffer, size_t *length);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    uint8_t *data_buffer = NULL;
    size_t data_length = 0;

    if (read_file(filename, &data_buffer, &data_length) != 0) {
        fprintf(stderr, "Error reading file: %s\n", filename);
        return EXIT_FAILURE;
    }

    uint32_t checksum_addition = calculate_checksum_addition(data_buffer, data_length);
    uint32_t checksum_xor = calculate_checksum_xor(data_buffer, data_length);
    uint32_t checksum_crc32 = calculate_checksum_crc32(data_buffer, data_length);

    printf("Checksum (Addition) : 0x%08X\n", checksum_addition);
    printf("Checksum (XOR)      : 0x%08X\n", checksum_xor);
    printf("Checksum (CRC32)    : 0x%08X\n", checksum_crc32);

    free(data_buffer);
    return EXIT_SUCCESS;
}

uint32_t calculate_checksum_addition(const uint8_t *data, size_t length) {
    uint32_t checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += data[i];
    }
    return checksum;
}

uint32_t calculate_checksum_xor(const uint8_t *data, size_t length) {
    uint32_t checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum ^= data[i];
    }
    return checksum;
}

// Simple CRC32 calculation
uint32_t calculate_checksum_crc32(const uint8_t *data, size_t length) {
    uint32_t crc = 0xFFFFFFFF;
    for (size_t i = 0; i < length; i++) {
        crc ^= data[i];
        for (int j = 0; j < 8; j++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ 0xEDB88320;
            } else {
                crc >>= 1;
            }
        }
    }
    return ~crc;
}

void print_usage(const char *program_name) {
    printf("Usage: %s <filename>\n", program_name);
    printf("    <filename> - Path to the file to calculate checksum.\n");
}

int read_file(const char *filename, uint8_t **buffer, size_t *length) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        return -1;
    }
    
    fseek(file, 0, SEEK_END);
    *length = ftell(file);
    fseek(file, 0, SEEK_SET);

    *buffer = (uint8_t *)malloc(*length);
    if (!*buffer) {
        fclose(file);
        return -1;
    }

    fread(*buffer, 1, *length, file);
    fclose(file);
    return 0;
}