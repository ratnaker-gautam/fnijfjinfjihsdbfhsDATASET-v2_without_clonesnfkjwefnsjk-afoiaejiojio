//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define MAX_OUTPUT_SIZE 2048

void compress(const char* input, char* output) {
    int count = 1;
    int j = 0;
    
    for (int i = 0; i < strlen(input); i++) {
        // If the next character is the same as the current one, increase the count
        if (input[i] == input[i + 1]) {
            count++;
        } else {
            // Store the character and its count
            output[j++] = input[i];
            output[j++] = (char)(count + '0');
            count = 1; // Reset count
        }
    }
    output[j] = '\0'; // Null terminate the string
}

void decompress(const char *input, char *output) {
    int j = 0;

    for (int i = 0; i < strlen(input); i += 2) {
        char ch = input[i];
        int count = input[i + 1] - '0'; // Convert character to integer

        for (int k = 0; k < count; k++) {
            output[j++] = ch; // Repeat the character 'count' times
        }
    }
    output[j] = '\0'; // Null terminate the string
}

int main() {
    char input[MAX_INPUT_SIZE];
    char compressed[MAX_OUTPUT_SIZE];
    char decompressed[MAX_INPUT_SIZE];

    printf("Welcome to the Retro Compression Tool!\n");
    printf("Enter a string to compress (max %d characters):\n", MAX_INPUT_SIZE - 1);
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if exists
    input[strcspn(input, "\n")] = 0;

    printf("Original Input: %s\n", input);
    
    // Compress the input
    compress(input, compressed);
    
    printf("Compressed Output: %s\n", compressed);
    
    // Decompress the output
    decompress(compressed, decompressed);
    
    printf("Decompressed Output: %s\n", decompressed);
    
    // Validate decompression
    if (strcmp(input, decompressed) == 0) {
        printf("Success! The decompressed string matches the original input.\n");
    } else {
        printf("Error: The decompressed string does not match the original input.\n");
    }

    return 0;
}