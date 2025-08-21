//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform Run-Length Encoding
char* runLengthEncode(const char* input) {
    int length = strlen(input);
    char* encoded = (char*)malloc(2 * length + 1); // Allocate maximum size
    if (!encoded) {
        fprintf(stderr, "Memory allocation failed!\n");
        return NULL;
    }

    int count = 1; // Initialize count
    int pos = 0;   // Position for encoded string

    for (int i = 1; i <= length; i++) {
        // Check if the current character is the same as the previous one
        if (input[i] == input[i - 1]) {
            count++;
        } else {
            // Append previous character and its count to the encoded string
            pos += sprintf(encoded + pos, "%c%d", input[i - 1], count);
            count = 1; // Reset count for the new character
        }
    }
    encoded[pos] = '\0'; // Null-terminate the string

    return encoded; // Return the encoded string
}

// Function to perform Run-Length Decoding
char* runLengthDecode(const char* encoded) {
    int length = strlen(encoded);
    char* decoded = (char*)malloc(length * 10); // Allocate maximum size
    if (!decoded) {
        fprintf(stderr, "Memory allocation failed!\n");
        return NULL;
    }

    int pos = 0; // Position for decoded string

    for (int i = 0; i < length; i++) {
        char currentChar = encoded[i];
        i++;
        int count = encoded[i] - '0'; // Convert character to integer

        for (int j = 0; j < count; j++) {
            decoded[pos++] = currentChar; // Repeat the character count times
        }
    }
    decoded[pos] = '\0'; // Null-terminate the string

    return decoded; // Return the decoded string
}

int main() {
    // Sample input string
    const char* inputString = "aaabbbccccddddeeeef";

    printf("Original string: %s\n", inputString);

    // Compress the input string
    char* encodedString = runLengthEncode(inputString);
    if (encodedString) {
        printf("Encoded string: %s\n", encodedString);

        // Decompress the encoded string
        char* decodedString = runLengthDecode(encodedString);
        if (decodedString) {
            printf("Decoded string: %s\n", decodedString);
            free(decodedString); // Free allocated memory for decoded string
        }

        free(encodedString); // Free allocated memory for encoded string
    }

    return 0;
}