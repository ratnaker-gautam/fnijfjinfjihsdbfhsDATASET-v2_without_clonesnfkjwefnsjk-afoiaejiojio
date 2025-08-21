//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_LEN 1024

// Structure to store a compressed byte sequence
typedef struct {
    unsigned char *data;
    size_t size;
} CompressedData;

// Function to compress a byte sequence using run-length encoding
CompressedData *compress(unsigned char *input, size_t input_len) {
    // Allocate memory for the compressed data
    CompressedData *compressed = malloc(sizeof(CompressedData));
    compressed->data = malloc(input_len);

    // Initialize the compressed data size
    compressed->size = 0;

    // Iterate over the input data
    for (size_t i = 0; i < input_len;) {
        // Calculate the run length
        unsigned char current = input[i];
        size_t run_length = 1;
        while (i + run_length < input_len && input[i + run_length] == current) {
            run_length++;
        }

        // Store the run length and the byte value
        compressed->data[compressed->size++] = run_length;
        compressed->data[compressed->size++] = current;

        // Advance the input pointer
        i += run_length;
    }

    return compressed;
}

// Function to decompress a compressed byte sequence
unsigned char *decompress(CompressedData *compressed) {
    // Allocate memory for the decompressed data
    unsigned char *decompressed = malloc(MAX_LEN);

    // Initialize the decompressed data pointer
    unsigned char *ptr = decompressed;

    // Iterate over the compressed data
    for (size_t i = 0; i < compressed->size;) {
        // Get the run length and the byte value
        unsigned char run_length = compressed->data[i++];
        unsigned char current = compressed->data[i++];

        // Repeat the byte value run_length times
        while (run_length--) {
            *ptr++ = current;
        }
    }

    return decompressed;
}

// Function to print a compressed byte sequence
void print_compressed(CompressedData *compressed) {
    printf("Compressed data:\n");
    for (size_t i = 0; i < compressed->size; i++) {
        printf("%02X ", compressed->data[i]);
    }
    printf("\n");
}

int main() {
    // Input data
    unsigned char input[] = "AAAABBBCCCDDDEEEEEE";
    size_t input_len = strlen(input);

    // Compress the input data
    CompressedData *compressed = compress(input, input_len);

    // Print the compressed data
    print_compressed(compressed);

    // Decompress the compressed data
    unsigned char *decompressed = decompress(compressed);

    // Print the decompressed data
    printf("Decompressed data:\n%s\n", decompressed);

    // Free the allocated memory
    free(compressed->data);
    free(compressed);
    free(decompressed);

    return 0;
}