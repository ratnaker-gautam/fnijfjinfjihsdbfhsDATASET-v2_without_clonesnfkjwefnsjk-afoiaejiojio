//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compress(const char *input, char *output) {
    int len = strlen(input);
    int count;
    char currentChar;

    int i, j = 0;

    for(i = 0; i < len; i++) {
        currentChar = input[i];
        count = 1;

        // Count occurrences of the current character
        while(i + 1 < len && input[i + 1] == currentChar) {
            count++;
            i++;
        }

        // Store current character and its count in the output
        output[j++] = currentChar;
        j += snprintf(output + j, len - j, "%d", count);
    }
    
    output[j] = '\0';
}

void decompress(const char *input, char *output) {
    int len = strlen(input);
    int i = 0, j = 0;

    while (i < len) {
        char currentChar = input[i];
        i++;
        int count = 0;

        // Read the count
        while (i < len && input[i] >= '0' && input[i] <= '9') {
            count = count * 10 + (input[i] - '0');
            i++;
        }

        // Write the character count times to the output
        for (int k = 0; k < count; k++) {
            output[j++] = currentChar;
        }
    }

    output[j] = '\0';
}

int main() {
    const char *originalText = "aaabbbccdaaeee";
    
    // Allocate memory for compressed output
    char *compressedText = (char *)malloc(2 * strlen(originalText) + 1);
    char *decompressedText = (char *)malloc(strlen(originalText) + 1);
    
    // Check memory allocation
    if (compressedText == NULL || decompressedText == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    // Compress the original text
    compress(originalText, compressedText);
    printf("Original: %s\n", originalText);
    printf("Compressed: %s\n", compressedText);

    // Decompress the compressed text
    decompress(compressedText, decompressedText);
    printf("Decompressed: %s\n", decompressedText);

    // Free allocated memory
    free(compressedText);
    free(decompressedText);

    return 0;
}