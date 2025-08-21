//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compress(const char *input, char *output) {
    int len = strlen(input);
    int count = 1;
    int index = 0;

    for (int i = 0; i < len; i++) {
        // Check for consecutive characters
        if (i < len - 1 && input[i] == input[i + 1]) {
            count++;
        } else {
            // Append current character and its count to output
            output[index++] = input[i];
            // Convert count to string and append
            if (count > 1) {
                index += sprintf(&output[index], "%d", count);
            }
            count = 1; // Reset count
        }
    }
    output[index] = '\0'; // Null-terminate the compressed string
}

void decompress(const char *input, char *output) {
    int index = 0;
    int len = strlen(input);
    
    for (int i = 0; i < len; i++) {
        // Current character
        char currentChar = input[i];
        output[index++] = currentChar;

        // Check for count if it follows the character
        if (i + 1 < len && isdigit(input[i + 1])) {
            int count = 0;

            // Loop through the digits for the count
            while (i + 1 < len && isdigit(input[++i])) {
                count = count * 10 + (input[i] - '0');
            }
            // Expand the character count times
            for (int j = 1; j < count; j++) {
                output[index++] = currentChar;
            }
        }
    }
    output[index] = '\0'; // Null-terminate the decompressed string
}

int main() {
    char input[256];
    char compressed[512];
    char decompressed[512];

    printf("Enter a string to compress: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    compress(input, compressed);
    printf("Compressed string: %s\n", compressed);

    decompress(compressed, decompressed);
    printf("Decompressed string: %s\n", decompressed);

    // Additional verification of correctness
    if (strcmp(input, decompressed) == 0) {
        printf("Success: The decompressed string matches the original!\n");
    } else {
        printf("Error: The decompressed string does not match the original.\n");
    }

    return 0;
}