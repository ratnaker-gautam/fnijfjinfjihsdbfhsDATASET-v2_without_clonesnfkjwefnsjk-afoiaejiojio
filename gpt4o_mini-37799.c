//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 1024
#define MAX_OUTPUT 2048

// Function to perform Run-Length Encoding
void runLengthEncode(const char *input, char *output) {
    int n = strlen(input);
    int count;
    int index = 0;

    for (int i = 0; i < n; i++) {
        // Count occurrences of the same character
        count = 1;
        while (i + 1 < n && input[i] == input[i + 1]) {
            count++;
            i++;
        }
        // Append count and character to output
        index += sprintf(output + index, "%d%c", count, input[i]);
    }
    output[index] = '\0'; // Null-terminate the output string
}

// Function to perform Run-Length Decoding
void runLengthDecode(const char *input, char *output) {
    int index = 0;
    int count;
    char ch;

    while (*input) {
        // Read number (count)
        count = 0;
        while (*input >= '0' && *input <= '9') {
            count = count * 10 + (*input - '0');
            input++;
        }
        // Read character
        ch = *input;
        input++;
        // Expand the count and character into the output
        for (int i = 0; i < count; i++) {
            output[index++] = ch;
        }
    }
    output[index] = '\0'; // Null-terminate the output string
}

int main() {
    char input[MAX_INPUT];
    char compressed[MAX_OUTPUT];
    char decompressed[MAX_OUTPUT];

    printf("Enter a string to compress (up to 1024 characters): ");
    fgets(input, MAX_INPUT, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove the newline character

    // Compress the input string
    runLengthEncode(input, compressed);
    printf("Compressed string: %s\n", compressed);

    // Decompress the compressed string
    runLengthDecode(compressed, decompressed);
    printf("Decompressed string: %s\n", decompressed);

    return 0;
}