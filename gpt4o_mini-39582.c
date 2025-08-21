//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void compress(const char *input, char *output);
void decompress(const char *input, char *output);

// Helper function to determine the maximum size needed for output buffer during decompression
int getDecompressSize(const char *input);

// Simple run-length encoding (RLE) based compression algorithm
void compress(const char *input, char *output) {
    int count;
    char currentChar;
    int index = 0;

    for (int i = 0; i < strlen(input); i++) {
        count = 1;
        currentChar = input[i];

        // Count occurrences of the current character
        while (i + 1 < strlen(input) && input[i] == input[i + 1]) {
            count++;
            i++;
        }

        // Store the character and its count
        index += sprintf(&output[index], "%c%d", currentChar, count);
    }
    output[index] = '\0'; // Null-terminate the output string
}

// Decompression function for run-length encoded data
void decompress(const char *input, char *output) {
    int index = 0;
    for (int i = 0; i < strlen(input); i++) {
        char currentChar = input[i++];
        int count = 0;

        // Obtain the count of the character
        while (i < strlen(input) && isdigit(input[i])) {
            count = count * 10 + (input[i] - '0');
            i++;
        }
        i--; // Step back as the outer loop will increment `i` again

        // Expand the character `count` times
        for (int j = 0; j < count; j++) {
            output[index++] = currentChar;
        }
    }
    output[index] = '\0'; // Null-terminate the output string
}

// Calculates the size required for decompressed string based on the encoded input
int getDecompressSize(const char *input) {
    int size = 0;
    int i = 0;

    while (input[i] != '\0') {
        char currentChar = input[i++];
        while (i < strlen(input) && isdigit(input[i])) {
            int count = 0;
            while (i < strlen(input) && isdigit(input[i])) {
                count = count * 10 + (input[i] - '0');
                i++;
            }
            size += count; // The total size of the expanded characters
        }
    }

    return size;
}

int main() {
    char input[1000];
    char compressed[2000]; // Ensure enough space for compressed data
    char decompressed[1000]; // Buffer for decompressed data

    // Getting user input
    printf("Enter a string to compress: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if it's there
    input[strcspn(input, "\n")] = 0;

    // Perform compression
    compress(input, compressed);
    printf("Compressed: %s\n", compressed);

    // Decompression
    int decompressedSize = getDecompressSize(compressed);
    decompress(compressed, decompressed);
    printf("Decompressed: %s\n", decompressed);

    // Verify integrity of the decompression
    if (strcmp(input, decompressed) == 0) {
        printf("Success: The original and decompressed strings match!\n");
    } else {
        printf("Error: The strings do not match.\n");
    }

    return 0;
}