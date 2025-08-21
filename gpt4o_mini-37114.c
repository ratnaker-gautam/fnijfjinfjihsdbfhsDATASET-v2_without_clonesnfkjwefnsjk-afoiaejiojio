//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compressRLE(const char *input, char *output) {
    int count, i, j = 0;
    int len = strlen(input);

    for (i = 0; i < len; i++) {
        // Count occurrences of the current character
        count = 1;
        while (i + 1 < len && input[i] == input[i + 1]) {
            count++;
            i++;
        }
        // Store the character and its count in the output
        j += sprintf(output + j, "%c%d", input[i], count);
    }
    output[j] = '\0'; // Null-terminate the output string
}

void decompressRLE(const char *input, char *output) {
    int i, j = 0;
    for (i = 0; input[i] != '\0'; i++) {
        char currentChar = input[i];
        i++;
        int count = 0;

        // Read the count
        while (input[i] >= '0' && input[i] <= '9') {
            count = count * 10 + (input[i] - '0');
            i++;
        }
        i--; // Adjust index back after the loop

        // Expand the current character by its count
        for (int k = 0; k < count; k++) {
            output[j++] = currentChar;
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    char input[256];
    char compressed[512];
    char decompressed[256];

    printf("Enter a string to compress: ");
    // Get user input
    fgets(input, sizeof(input), stdin);
    // Remove newline character from input, if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Compress the input using RLE
    compressRLE(input, compressed);
    printf("Compressed: %s\n", compressed);

    // Decompress the compressed string
    decompressRLE(compressed, decompressed);
    printf("Decompressed: %s\n", decompressed);

    return 0;
}