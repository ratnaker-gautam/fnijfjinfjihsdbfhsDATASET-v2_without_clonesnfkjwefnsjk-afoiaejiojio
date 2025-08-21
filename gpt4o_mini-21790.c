//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void rleCompress(const char *input, char *output) {
    int count, i, j = 0;
    int len = strlen(input);
    
    for (i = 0; i < len; i++) {
        // Count occurrences of each character
        count = 1; // There's at least one occurrence
        while (i + 1 < len && input[i] == input[i + 1]) {
            count++;
            i++;
        }
        
        // Write the character and its count to the output
        output[j++] = input[i]; // Write character
        output[j++] = count + '0'; // Write count as character
    }
    output[j] = '\0'; // Null-terminate the output string
}

void rleDecompress(const char *input, char *output) {
    int i, j = 0;
    
    for (i = 0; input[i] != '\0'; i += 2) {
        char ch = input[i];
        int count = input[i + 1] - '0'; // Convert character count to integer

        for (int k = 0; k < count; k++) {
            output[j++] = ch; // Repeat the character count times
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    char input[100], compressed[200], decompressed[100];

    // Get user input
    printf("Enter a string to compress: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input if present
    input[strcspn(input, "\n")] = 0;

    // Compress the input string
    rleCompress(input, compressed);
    printf("Compressed string: %s\n", compressed);

    // Decompress the string back to original
    rleDecompress(compressed, decompressed);
    printf("Decompressed string: %s\n", decompressed);

    return 0;
}