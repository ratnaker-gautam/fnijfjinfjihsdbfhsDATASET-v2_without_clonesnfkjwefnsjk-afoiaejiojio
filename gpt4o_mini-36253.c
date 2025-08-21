//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compress(const char *input, char *output) {
    int count = 1; // The count of the current character
    int j = 0; // Output string index

    // We shall traverse the string of the input
    for (int i = 0; i < strlen(input); i++) {
        // If we reach the end or the current character is not the same as the next
        if (i + 1 == strlen(input) || input[i] != input[i + 1]) {
            // Add current character to the output
            output[j++] = input[i];
            // Add count if greater than 1
            if (count > 1) {
                j += sprintf(output + j, "%d", count);
            }
            count = 1; // Reset count for new character
        } else {
            // Count the occurrences
            count++;
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

void decompress(const char *input, char *output) {
    int j = 0; // Output string index
    for (int i = 0; i < strlen(input); i++) {
        output[j++] = input[i]; // Copy character
        // If the next element is a digit, repeat the current character
        if (i + 1 < strlen(input) && isdigit(input[i + 1])) {
            int count = input[++i] - '0'; // Retrieve the count
            for (int k = 1; k < count; k++) {
                output[j++] = input[i - 1]; // Add the character `count-1` times
            }
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    // The portal of compression unfolds here!
    char original[256];  // Original message, vast and empty
    char compressed[512]; // The revealed secret, cloaked in brevity
    char decompressed[256]; // Return to the original form

    // An echoing voice beckons for input
    printf("Enter a string to compress (Max 255 characters): ");
    fgets(original, sizeof(original), stdin);
    
    // Remove the newline character if it exists
    original[strcspn(original, "\n")] = '\0';

    // Only proceed if there are characters to compress
    if(strlen(original) == 0) {
        printf("No input provided! The void echoes...\n");
        return 1; 
    }

    // The magic of compression is invoked!
    compress(original, compressed);
    
    // The veil is lifted, revealing the compact message
    printf("Compressed: %s\n", compressed);

    // In a dance of reversal, we aim to decompress
    decompress(compressed, decompressed);
    
    // A return to the familiar form, as if time unwinds
    printf("Decompressed: %s\n", decompressed);

    return 0; // As all tales reach their end, so does this
}