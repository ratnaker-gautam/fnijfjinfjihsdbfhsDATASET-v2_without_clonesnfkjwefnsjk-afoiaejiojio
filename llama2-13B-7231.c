//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1024
#define CHAR_MAP_SIZE 256

// Structure to store the character frequency map
typedef struct {
    unsigned char freq[CHAR_MAP_SIZE];
    size_t size;
} char_map_t;

// Function to compress the input string
char *compress(char *input, size_t len) {
    // Create an empty compressed string
    char *compressed = malloc(len * 2);
    size_t compressed_len = 0;

    // Initialize the character frequency map
    char_map_t map;
    memset(map.freq, 0, sizeof(map.freq));
    map.size = CHAR_MAP_SIZE;

    // Iterate over the input string and update the character frequency map
    for (size_t i = 0; i < len; i++) {
        unsigned char c = input[i];
        map.freq[c]++;
    }

    // Iterate over the character frequency map and compress the input string
    for (size_t i = 0; i < CHAR_MAP_SIZE; i++) {
        if (map.freq[i] > 0) {
            // Compress the current character
            unsigned char c = i;
            compressed_len++;
            compressed[compressed_len - 1] = c;

            // Encode the frequency of the current character
            for (size_t j = 1; j < map.freq[i]; j++) {
                c = (c << 1) + (j & 1);
            }
            compressed[compressed_len - 1] = c;
        }
    }

    // Return the compressed string
    return compressed;
}

// Function to decompress the input string
char *decompress(char *input, size_t len) {
    // Create an empty decompressed string
    char *decompressed = malloc(len);
    size_t decompressed_len = 0;

    // Initialize the character frequency map
    char_map_t map;
    memset(map.freq, 0, sizeof(map.freq));
    map.size = CHAR_MAP_SIZE;

    // Iterate over the compressed string and update the character frequency map
    for (size_t i = 0; i < len; i++) {
        unsigned char c = input[i];
        map.freq[c]++;
    }

    // Iterate over the character frequency map and decompress the input string
    for (size_t i = 0; i < CHAR_MAP_SIZE; i++) {
        if (map.freq[i] > 0) {
            // Decompress the current character
            unsigned char c = i;
            decompressed_len++;
            decompressed[decompressed_len - 1] = c;

            // Decode the frequency of the current character
            for (size_t j = 1; j < map.freq[i]; j++) {
                c = (c << 1) + (j & 1);
            }
            decompressed[decompressed_len - 1] = c;
        }
    }

    // Return the decompressed string
    return decompressed;
}

int main() {
    char input[] = "Hello, World!";
    size_t len = strlen(input);

    // Compress the input string
    char *compressed = compress(input, len);
    printf("Compressed string: %s\n", compressed);

    // Decompress the compressed string
    char *decompressed = decompress(compressed, len);
    printf("Decompressed string: %s\n", decompressed);

    free(compressed);
    free(decompressed);
    return 0;
}