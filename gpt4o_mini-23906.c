//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform run-length encoding
char* rle_compress(const char* input) {
    int length = strlen(input);
    // Buffer size estimation. This may be larger than needed.
    char* output = malloc(length * 2 + 1);
    if (!output) {
        perror("Failed to allocate memory.");
        exit(EXIT_FAILURE);
    }

    int count = 1;
    int index = 0;

    for (int i = 0; i < length; i++) {
        if (input[i] == input[i + 1]) {
            count++;
        } else {
            index += sprintf(output + index, "%c%d", input[i], count);
            count = 1;
        }
    }

    output[index] = '\0'; // Null-terminate the string
    return output;
}

// Function to perform run-length decoding
char* rle_decompress(const char* input) {
    char* output = malloc(strlen(input) * 2 + 1); // Worst-case buffer size
    if (!output) {
        perror("Failed to allocate memory.");
        exit(EXIT_FAILURE);
    }

    int index = 0;
    for (int i = 0; i < strlen(input); i += 2) {
        char current_char = input[i];
        int count = input[i + 1] - '0'; // Convert char to int
        for (int j = 0; j < count; j++) {
            output[index++] = current_char;
        }
    }

    output[index] = '\0'; // Null-terminate the string
    return output;
}

// Main function to demonstrate compression and decompression
int main() {
    const char* original = "aaabbbccddddeee"; // Sample input string
    printf("Original string: %s\n", original);

    char* compressed = rle_compress(original);
    printf("Compressed string: %s\n", compressed);

    char* decompressed = rle_decompress(compressed);
    printf("Decompressed string: %s\n", decompressed);

    // Free allocated memory
    free(compressed);
    free(decompressed);
    
    return 0;
}