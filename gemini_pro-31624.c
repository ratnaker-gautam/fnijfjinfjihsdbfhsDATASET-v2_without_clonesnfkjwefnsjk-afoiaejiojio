//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

// Custom compression algorithm
char* compress(char* input) {
    // Count consecutive characters
    int counts[256] = {0};
    for (int i = 0; input[i]; i++) {
        counts[input[i]]++;
    }

    // Allocate memory for compressed string
    int compressed_size = 0;
    for (int i = 0; i < 256; i++) {
        if (counts[i]) compressed_size += 2; // One for character, one for count
    }
    char* compressed = malloc(compressed_size + 1);

    // Compress the string
    int pos = 0;
    for (int i = 0; i < 256; i++) {
        if (counts[i]) {
            compressed[pos++] = i;
            compressed[pos++] = counts[i];
        }
    }
    compressed[pos] = '\0';

    return compressed;
}

// Custom decompression algorithm
char* decompress(char* compressed) {
    // Count the size of decompressed string
    int decompressed_size = 0;
    for (int i = 0; compressed[i]; i += 2) {
        decompressed_size += compressed[i + 1];
    }

    // Allocate memory for decompressed string
    char* decompressed = malloc(decompressed_size + 1);

    // Decompress the string
    int pos = 0;
    for (int i = 0; compressed[i]; i += 2) {
        for (int j = 0; j < compressed[i + 1]; j++) {
            decompressed[pos++] = compressed[i];
        }
    }
    decompressed[pos] = '\0';

    return decompressed;
}

int main() {
    // Input string
    char* input = "example string";

    // Compress the string
    char* compressed = compress(input);

    // Decompress the compressed string
    char* decompressed = decompress(compressed);

    // Print the original, compressed, and decompressed strings
    printf("Original string: %s\n", input);
    printf("Compressed string: %s\n", compressed);
    printf("Decompressed string: %s\n", decompressed);

    // Free the allocated memory
    free(compressed);
    free(decompressed);

    return 0;
}