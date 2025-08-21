//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: ultraprecise
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define BLOCK_SIZE 1024
#define CHECKSUM_SIZE 4

typedef uint32_t checksum_t;

static inline void swap_bytes(uint8_t *data, size_t size) {
    for (size_t i = 0; i < size / 2; ++i) {
        uint8_t temp = data[i];
        data[i] = data[size - i - 1];
        data[size - i - 1] = temp;
    }
}

static checksum_t calculate_checksum(const void *data, size_t size) {
    const uint8_t *buffer = data;
    checksum_t sum = 0;
    size_t remaining = size;

    while (remaining) {
        size_t read = (remaining < BLOCK_SIZE) ? remaining : BLOCK_SIZE;
        uint32_t block_sum = 0;

        for (size_t i = 0; i < read; ++i) {
            block_sum += buffer[i];
        }

        swap_bytes((uint8_t *)&block_sum, sizeof(block_sum));
        sum += block_sum;
        remaining -= read;
        buffer += read;
    }

    swap_bytes((uint8_t *)&sum, sizeof(sum));
    return sum;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);
    rewind(file);

    uint8_t *buffer = (uint8_t *)calloc(file_size, sizeof(uint8_t));
    if (!buffer) {
        perror("Error allocating memory");
        fclose(file);
        return 1;
    }

    size_t bytes_read = fread(buffer, sizeof(uint8_t), file_size, file);
    if (bytes_read != file_size) {
        fprintf(stderr, "Error reading file\n");
        free(buffer);
        fclose(file);
        return 1;
    }

    checksum_t checksum = calculate_checksum(buffer, file_size);

    printf("File checksum:\n");
    for (size_t i = 0; i < CHECKSUM_SIZE; ++i) {
        printf("%.2X", ((uint8_t *)&checksum)[i]);
    }
    printf("\n");

    free(buffer);
    fclose(file);
    return 0;
}