//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

// Function prototype
void compress(const char *input, char *output, int *index, int count, char current);
void repeat_count(const char *input, char *output);

// Recursive function to compress the input string
void compress(const char *input, char *output, int *index, int count, char current) {
    // Base case: if the input string ends
    if (*input == '\0') {
        if (count > 0) {
            output[(*index)++] = current;  // Add current character
            output[(*index)++] = count + '0';  // Add count as character
        }
        return;
    }

    // Check if the current character matches the next character
    if (*input == current) {
        compress(input + 1, output, index, count + 1, current); // Count same characters
    } else {
        if (count > 0) {
            output[(*index)++] = current;  // Add current character
            output[(*index)++] = count + '0';  // Add count as character
        }
        // Call recursively for the next character
        compress(input + 1, output, index, 1, *input);
    }
}

// Wrapper function to initialize the compression
void repeat_count(const char *input, char *output) {
    int index = 0;
    if (input[0] != '\0') {
        compress(input + 1, output, &index, 1, input[0]); // Initialize with first character
    }
    output[index] = '\0';  // Null terminate the output string
}

int main() {
    char input[MAX_SIZE];
    char output[MAX_SIZE];

    printf("Enter a string to compress: ");
    fgets(input, MAX_SIZE, stdin);

    // Remove newline character from input if present
    input[strcspn(input, "\n")] = '\0';

    repeat_count(input, output);
    
    printf("Compressed string: %s\n", output);

    return 0;
}