//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024

// Function to compress the data using a simple run-length encoding algorithm
void compress(const char *input, char *output) {
    int count = 1;
    int output_index = 0;
    int length = strlen(input);

    for (int i = 0; i < length; i++) {
        // Count occurrences of the current character
        if (i < length - 1 && input[i] == input[i + 1]) {
            count++;
        } else {
            // Write the character and its count to output
            output_index += snprintf(output + output_index, MAX_INPUT_SIZE - output_index, "%c%d", input[i], count);
            count = 1; // Reset count for the next character
        }
    }
    output[output_index] = '\0'; // Null-terminate the output string
}

// Function to decompress the data
void decompress(const char *input, char *output) {
    int output_index = 0;
    int length = strlen(input);
    char ch;
    int count;

    for (int i = 0; i < length; i++) {
        ch = input[i]; // Character to be repeated
        count = 0;

        // Read the number following the character
        while (i + 1 < length && isdigit(input[i + 1])) {
            count = count * 10 + (input[++i] - '0');
        }

        // Repeat the character 'count' times
        for (int j = 0; j < count; j++) {
            output[output_index++] = ch;
        }
    }
    output[output_index] = '\0'; // Null-terminate the output string
}

// Main function to utilize the compression and decompression functions
int main() {
    char input[MAX_INPUT_SIZE];
    char compressed[MAX_INPUT_SIZE];
    char decompressed[MAX_INPUT_SIZE];

    printf("Enter a string to compress (max %d characters): ", MAX_INPUT_SIZE - 1);
    fgets(input, sizeof(input), stdin);
    
    // Removing trailing newline character
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Compress
    compress(input, compressed);
    printf("Compressed: %s\n", compressed);

    // Decompress
    decompress(compressed, decompressed);
    printf("Decompressed: %s\n", decompressed);

    return 0;
}