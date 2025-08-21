//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

// Function declarations
void compress(const char *input, char *output);
void decompress(const char *input, char *output);
void trim_newline(char *str);

int main() {
    char input[MAX_SIZE];
    char compressed[MAX_SIZE];
    char decompressed[MAX_SIZE];

    printf("Enter the string to compress: ");
    fgets(input, sizeof(input), stdin);
    trim_newline(input); // Remove the newline character from input

    compress(input, compressed);
    printf("Compressed: %s\n", compressed);

    decompress(compressed, decompressed);
    printf("Decompressed: %s\n", decompressed);

    return 0;
}

// Function to perform run-length encoding compression
void compress(const char *input, char *output) {
    int count;
    char lastChar;
    int index = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        count = 1;
        lastChar = input[i];

        while (input[i + 1] == lastChar) {
            count++;
            i++;
        }

        // Append current character and its count to output
        index += snprintf(output + index, MAX_SIZE - index, "%c%d", lastChar, count);
    }

    output[index] = '\0'; // Null-terminate the compressed string
}

// Function to perform run-length decoding
void decompress(const char *input, char *output) {
    int index = 0;
    char charBuffer;
    int count;

    for (int i = 0; input[i] != '\0'; i++) {
        charBuffer = input[i++];
        count = 0;

        // Read the number following the character
        while (input[i] >= '0' && input[i] <= '9') {
            count = count * 10 + (input[i] - '0');
            i++;
        }
        i--; // We have gone one index too far

        // Expand the character `count` times into output
        for (int j = 0; j < count; j++) {
            output[index++] = charBuffer;
        }
    }

    output[index] = '\0'; // Null-terminate the decompressed string
}

// Trim newline character from string
void trim_newline(char *str) {
    size_t length = strlen(str);
    if (length > 0 && str[length - 1] == '\n') {
        str[length - 1] = '\0';
    }
}