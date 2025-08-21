//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform Run-Length Encoding
void RLECompress(const char *input, char *output) {
    int count, i, j = 0;
    int len = strlen(input);
    
    for (i = 0; i < len; i++) {
        // Count occurrences of character
        count = 1;
        while (i + 1 < len && input[i] == input[i + 1]) {
            count++;
            i++;
        }
        // Store character and its count
        output[j++] = input[i];
        output[j++] = count + '0'; // Convert count to character
    }
    output[j] = '\0'; // Null terminate the output string
}

// Function to perform Run-Length Decoding
void RLEDecompress(const char *input, char *output) {
    int i, j = 0;
    int len = strlen(input);
    
    for (i = 0; i < len; i += 2) {
        char currentChar = input[i];
        int count = input[i + 1] - '0'; // Convert character back to integer

        // Append the character `count` times
        for (int k = 0; k < count; k++) {
            output[j++] = currentChar;
        }
    }
    output[j] = '\0'; // Null terminate the output string
}

// Main function to test the RLE compression and decompression
int main() {
    const char *inputString = "aaabbbcccdddeeefff";
    
    char compressed[100];
    char decompressed[100];

    printf("Original String: %s\n", inputString);

    // Compress the input string
    RLECompress(inputString, compressed);
    printf("Compressed String: %s\n", compressed);

    // Decompress the compressed string
    RLEDecompress(compressed, decompressed);
    printf("Decompressed String: %s\n", decompressed);

    // Check if original and decompressed strings are the same
    if (strcmp(inputString, decompressed) == 0) {
        printf("Decompression successful! Original and decompressed strings match.\n");
    } else {
        printf("Error: Decompressed string does not match the original.\n");
    }

    return 0;
}