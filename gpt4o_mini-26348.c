//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 256
#define MAX_COMPRESSED_LEN 512

// Function to compress a string using a simple run-length encoding algorithm
void compress(const char *input, char *output) {
    int count = 1;
    int outIndex = 0;

    for (int i = 0; i < strlen(input); i++) {
        // If the current character is the same as the next, increment the count
        if (input[i] == input[i + 1]) {
            count++;
        } else {
            // Otherwise, store the character and the count in the output
            outIndex += sprintf(output + outIndex, "%c%d", input[i], count);
            count = 1; // Reset count for the next character
        }
    }
    output[outIndex] = '\0'; // Null-terminate the output string
}

// Function to decompress a string that was compressed using run-length encoding
void decompress(const char *input, char *output) {
    int outIndex = 0;
    
    for (int i = 0; i < strlen(input); i++) {
        char currentChar = input[i];
        int count = 0;

        // Read the number of repetitions
        while (i + 1 < strlen(input) && isdigit(input[i + 1])) {
            i++;
            count = count * 10 + (input[i] - '0');
        }

        // Append the repeated character to the output string
        for (int j = 0; j < count; j++) {
            output[outIndex++] = currentChar;
        }
    }
    output[outIndex] = '\0'; // Null-terminate the output string
}

int main() {
    char input[MAX_STR_LEN];
    char compressed[MAX_COMPRESSED_LEN];
    char decompressed[MAX_STR_LEN];

    printf("Enter a string to compress: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove trailing newline character

    printf("Original String: %s\n", input);
    
    compress(input, compressed);
    printf("Compressed String: %s\n", compressed);

    decompress(compressed, decompressed);
    printf("Decompressed String: %s\n", decompressed);

    if (strcmp(input, decompressed) == 0) {
        printf("Success: The decompressed string matches the original!\n");
    } else {
        printf("Error: The decompressed string does not match the original!\n");
    }

    return 0;
}