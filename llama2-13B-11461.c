//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024
#define BITS_PER_BYTE 8

// Structure to store the compressed data
typedef struct {
    unsigned char *data;
    size_t length;
} compressed_data_t;

// Function to compress the data
compressed_data_t *compress(const char *input) {
    // Step 1: Create a hash table of all the unique characters in the input string
    unsigned int hash_table[256];
    for (size_t i = 0; i < strlen(input); i++) {
        hash_table[input[i]]++;
    }

    // Step 2: Create a compressed data structure
    compressed_data_t *compressed = (compressed_data_t *)calloc(1, sizeof(compressed_data_t));
    compressed->data = (unsigned char *)calloc(hash_table[0] + 1, sizeof(unsigned char));
    compressed->length = 0;

    // Step 3: Loop through the input string and compress each character
    for (size_t i = 0; i < strlen(input); i++) {
        // If the current character is not in the hash table, add it and move on
        if (hash_table[input[i]] == 0) {
            compressed->data[compressed->length] = input[i];
            compressed->length++;
        }

        // If the current character is already in the hash table, find its index
        else {
            size_t index = hash_table[input[i]] - 1;

            // If the index is not negative, we have a repeat, so compress it
            if (index > -1) {
                compressed->data[compressed->length] = (index << 3) + (input[i] - 'a');
                compressed->length++;
            }
        }
    }

    return compressed;
}

// Function to decompress the data
char *decompress(const compressed_data_t *compressed) {
    // Step 1: Create an array to store the decompressed string
    char *decompressed = (char *)calloc(compressed->length, sizeof(char));

    // Step 2: Loop through the compressed data and decompress each character
    for (size_t i = 0; i < compressed->length; i++) {
        // If the current character is a repeat, decompress it
        if (compressed->data[i] >= (unsigned char)0x40) {
            size_t index = (compressed->data[i] - (unsigned char)0x40) >> 3;
            decompressed[i] = (char)((index << 3) + 'a');
        }
        // Otherwise, just copy the character as is
        else {
            decompressed[i] = compressed->data[i];
        }
    }

    return decompressed;
}

int main() {
    // Compress and decompress a sample string
    char input[] = "This is a sample string to test the compression algorithm.";
    compressed_data_t *compressed = compress(input);
    char *decompressed = decompress(compressed);

    // Print the original and decompressed strings
    printf("Original string: %s\n", input);
    printf("Decompressed string: %s\n", decompressed);

    // Free the memory allocated for the compressed data
    free(compressed->data);
    free(compressed);

    return 0;
}