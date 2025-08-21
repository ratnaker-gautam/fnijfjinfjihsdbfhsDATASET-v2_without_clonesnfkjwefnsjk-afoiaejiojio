//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void compress(const char *input, char *output);
void decompress(const char *input, char *output);

// A creative representation of the compression process
void compress(const char *input, char *output) {
    int count = 1;       // Count occurrences
    int index = 0;      // Index for output array
    int len = strlen(input);
    
    // Iterate through the input string
    for (int i = 1; i <= len; i++) {
        // If current character is same as previous
        if (input[i] == input[i - 1]) {
            count++;       // Increment count
        } else {
            // Append character and count to output
            index += sprintf(&output[index], "%c%d", input[i - 1], count);
            count = 1;     // Reset count for new character
        }
    }
    output[index] = '\0'; // Null-terminate the string
}

// A whimsical reverse operation leading to the original string
void decompress(const char *input, char *output) {
    int index = 0;  // Index for output array
    char currentChar;
    int count;
    
    // Parse through the compressed input
    for (int i = 0; input[i];) {
        currentChar = input[i++];
        count = 0;

        // Read the number following the character
        while (input[i] >= '0' && input[i] <= '9') {
            count = count * 10 + (input[i] - '0');
            i++;
        }

        // Append the character count times to the output
        for (int j = 0; j < count; j++) {
            output[index++] = currentChar;
        }
    }
    output[index] = '\0'; // Null-terminate the string
}

// Helper function to display results
void displayResults(const char *original, const char *compressed, const char *decompressed) {
    printf("Original: \t%s\n", original);
    printf("Compressed: \t%s\n", compressed);
    printf("Decompressed: \t%s\n", decompressed);
}

int main() {
    const char *original = "aaabbbcccaaa"; // Artful Compression
    char compressed[100];  // Space for compressed string
    char decompressed[100]; // Space for decompressed string

    // Compress the original string
    compress(original, compressed);

    // Decompress back to original
    decompress(compressed, decompressed);

    // Display all results
    displayResults(original, compressed, decompressed);

    return 0;
}