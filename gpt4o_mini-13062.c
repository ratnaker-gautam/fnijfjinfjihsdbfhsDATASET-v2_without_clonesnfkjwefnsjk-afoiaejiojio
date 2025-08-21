//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPRESSED_SIZE 1024

// Function to perform run-length encoding (RLE)
char* run_length_encode(const char* input) {
    int length = strlen(input);
    if (length == 0) return strdup("");

    char* compressed = malloc(MAX_COMPRESSED_SIZE);
    if (!compressed) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    int compressedIndex = 0;
    int count = 1;

    for (int i = 1; i <= length; i++) {
        // Check if current character is the same as the previous one
        if (i < length && input[i] == input[i - 1]) {
            count++;
        } else {
            // Append the character
            compressed[compressedIndex++] = input[i - 1];
            // Append the count, if more than 1
            if (count > 1) {
                compressedIndex += sprintf(&compressed[compressedIndex], "%d", count);
            }
            count = 1; // Reset the count for the next character
        }
    }

    compressed[compressedIndex] = '\0'; // Null-terminate the string
    return compressed; // Return the compressed string
}

// Function to perform run-length decoding (undo the compression)
char* run_length_decode(const char* input) {
    int length = strlen(input);
    char* decoded = malloc(length * 2); // Allocation size should be large enough
    if (!decoded) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    int decodedIndex = 0;

    for (int i = 0; i < length; i++) {
        char currentChar = input[i];
        int count = 0;

        // Check if the next character is a digit (count)
        while (i + 1 < length && isdigit(input[i + 1])) {
            count = count * 10 + (input[++i] - '0'); // Build the count
        }

        // If no count found, default to 1
        if (count == 0) count = 1;

        // Append the character 'count' times to the decoded string
        for (int j = 0; j < count; j++) {
            decoded[decodedIndex++] = currentChar;
        }
    }

    decoded[decodedIndex] = '\0'; // Null-terminate the string
    return decoded; // Return the decoded string
}

// Main function demonstrating the algorithm
int main() {
    const char* original = "aaabbbbccdddddde";
    
    printf("Original: %s\n", original);
    
    // Compress the original string
    char* compressed = run_length_encode(original);
    printf("Compressed: %s\n", compressed);
    
    // Decompress the compressed string
    char* decompressed = run_length_decode(compressed);
    printf("Decompressed: %s\n", decompressed);
    
    // Free allocated memory
    free(compressed);
    free(decompressed);
    
    return 0;
}