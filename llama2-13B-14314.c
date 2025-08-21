//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: protected
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#define BUFFER_SIZE 1024

// Structure to hold the compressed data
typedef struct {
    uint8_t *data;
    size_t size;
} compressed_data_t;

// Function to compress a string
compressed_data_t *compress(const char *str) {
    // Step 1: Run-length encoding
    size_t len = strlen(str);
    uint8_t *data = (uint8_t *)calloc(len, 1);
    size_t i = 0;
    for (; i < len; i++) {
        data[i] = (uint8_t)str[i];
        if (i > 0 && data[i-1] == data[i]) {
            // Run-length encoding
            data[i] = (uint8_t)((i - 1) + (data[i-1] << 1));
        }
    }

    // Step 2: Bit-packing
    size_t bits = 0;
    for (i = 0; i < len; i++) {
        bits += (data[i] & 0x1) ? 1 : 0;
        data[i] = (uint8_t)bits;
        bits >>= 1;
    }

    // Step 3: Compress the data
    compressed_data_t *cd = (compressed_data_t *)calloc(1, sizeof(compressed_data_t));
    cd->data = data;
    cd->size = len;

    return cd;
}

// Function to decompress the compressed data
compressed_data_t *decompress(const compressed_data_t *cd) {
    size_t i = 0;
    size_t bits = 0;
    uint8_t *data = (uint8_t *)calloc(cd->size, 1);

    // Step 1: De-bit-packing
    for (i = 0; i < cd->size; i++) {
        bits = (data[i] & 0x1) ? 1 : 0;
        data[i] = (uint8_t)bits;
        bits >>= 1;
    }

    // Step 2: De-run-length-decode
    for (i = 0; i < cd->size; i++) {
        if (data[i] > 0) {
            // De-run-length-decode
            size_t j = 0;
            while (j < data[i]) {
                data[i + j] = (uint8_t)((j << 1) + (data[i + j - 1] << 1));
                j++;
            }
            data[i + j] = 0;
        }
    }

    return cd;
}

int main() {
    // Compress a string
    const char *str = "Hello, world!";
    compressed_data_t *cd = compress(str);

    // Print the compressed data
    printf("Compressed data: ");
    for (size_t i = 0; i < cd->size; i++) {
        printf("%02x", cd->data[i]);
    }
    printf("\n");

    // Decompress the data
    compressed_data_t *cd_decompressed = decompress(cd);

    // Print the decompressed data
    printf("Decompressed data: ");
    for (size_t i = 0; i < cd_decompressed->size; i++) {
        printf("%c", cd_decompressed->data[i]);
    }
    printf("\n");

    return 0;
}