//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compressRLE(char *input, char *output) {
    int count;
    int i, j = 0; 

    for (i = 0; i < strlen(input); i++) {
        // Count occurrences of the same character
        count = 1;
        while (i + 1 < strlen(input) && input[i] == input[i + 1]) {
            count++;
            i++;
        }
        // Store character and its count in the output
        output[j++] = input[i];
        output[j++] = count + '0';  // converting count to char
    }
    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    char input[256];
    char *compressed;

    printf("Welcome to the Run-Length Encoding Compression Program!\n");
    printf("Please enter a string to compress (max 255 characters): ");
    
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove the newline character

    // Allocate enough space for compressed data (worst case estimation)
    compressed = (char *)malloc(2 * strlen(input) + 1);
    if (compressed == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    // Perform compression
    compressRLE(input, compressed);

    // Display results
    printf("Original String: %s\n", input);
    printf("Compressed String: %s\n", compressed);

    // Free allocated memory
    free(compressed);

    return 0;
}