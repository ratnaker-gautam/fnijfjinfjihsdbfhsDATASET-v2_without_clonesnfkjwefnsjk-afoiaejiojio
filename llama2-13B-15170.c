//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: optimized
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// Structure to store the compressed data
typedef struct {
    uint32_t length;
    uint8_t data[BUFFER_SIZE];
} compressed_data_t;

// Compression function
compressed_data_t* compress(const uint8_t* input, size_t length) {
    // Initialize the compressed data structure
    compressed_data_t* cd = (compressed_data_t*) malloc(sizeof(compressed_data_t));
    cd->length = 0;

    // Iterate over the input data
    for (size_t i = 0; i < length; i++) {
        // Check if the current character is a repeat
        if (i < length - 1 && input[i] == input[i + 1]) {
            // If it is, increase the repeat count
            if (cd->length < BUFFER_SIZE) {
                cd->data[cd->length] = input[i];
                cd->length++;
            }
        } else {
            // If it's not a repeat, add it to the compressed data
            if (cd->length > 0) {
                cd->data[cd->length] = input[i];
                cd->length++;
            }
        }
    }

    // Compress the data by finding runs of repeated characters and replacing them with a single byte
    for (size_t i = 0; i < cd->length; i++) {
        size_t j = i + 1;
        while (j < cd->length && cd->data[i] == cd->data[j]) {
            j++;
        }
        cd->data[i] = cd->data[i] + (j - i);
    }

    return cd;
}

// Decompression function
void decompress(const compressed_data_t* cd, uint8_t* output) {
    size_t i = 0;
    size_t j = 0;

    // Iterate over the compressed data
    for (size_t k = 0; k < cd->length; k++) {
        // If the current byte is a repeat count, decompress it
        if (cd->data[k] > 0) {
            // Decompress the repeat count
            for (size_t l = 0; l < cd->data[k]; l++) {
                output[i++] = cd->data[j];
                j++;
            }
        } else {
            // If the current byte is not a repeat count, just copy it
            output[i++] = cd->data[j];
        }
    }
}

int main() {
    // Compress and decompress a sample input
    uint8_t input[] = "Hello, world!";
    size_t length = strlen(input);
    compressed_data_t* cd = compress(input, length);
    uint8_t output[length];
    decompress(cd, output);

    // Print the original and compressed inputs
    printf("Original input: %s\n", input);
    printf("Compressed input: %s\n", cd->data);

    // Print the decompressed output
    printf("Decompressed output: %s\n", output);

    return 0;
}