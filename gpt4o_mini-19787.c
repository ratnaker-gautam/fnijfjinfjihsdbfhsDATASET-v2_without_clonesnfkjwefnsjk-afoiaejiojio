//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to perform Run-Length Encoding
void runLengthEncode(const char *input, char *output) {
    int count;
    int outputIndex = 0;
    
    for (int i = 0; i < strlen(input); i++) {
        count = 1; // Reset count for the new character
        
        // Count occurrences of the current character
        while (i < strlen(input) - 1 && input[i] == input[i + 1]) {
            count++;
            i++;
        }
        
        // Write the character and its count to output
        output[outputIndex++] = input[i];
        output[outputIndex++] = count + '0'; // Convert count to character
    }
    output[outputIndex] = '\0'; // Null terminate the output string
}

// Function to perform Run-Length Decoding
void runLengthDecode(const char *input, char *output) {
    int outputIndex = 0;
    
    for (int i = 0; i < strlen(input); i += 2) {
        char character = input[i];
        int count = input[i + 1] - '0'; // Convert character to integer
        
        // Append character to output count times
        for (int j = 0; j < count; j++) {
            output[outputIndex++] = character;
        }
    }
    output[outputIndex] = '\0'; // Null terminate the output string
}

int main() {
    char input[MAX_LENGTH];
    char compressed[MAX_LENGTH];
    char decompressed[MAX_LENGTH];

    // Get user input
    printf("Enter a string to compress (max %d characters): ", MAX_LENGTH - 1);
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove the newline character

    // Compress the input string
    runLengthEncode(input, compressed);
    printf("Compressed string: %s\n", compressed);

    // Decompress the compressed string
    runLengthDecode(compressed, decompressed);
    printf("Decompressed string: %s\n", decompressed);

    return 0;
}