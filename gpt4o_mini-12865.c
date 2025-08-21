//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a maximum size for the input string and compressed output
#define MAX_SIZE 1024
#define MAX_COMPRESSED_SIZE 2048

// Function to perform run-length encoding compression
void runLengthEncode(const char *input, char *output) {
    int count;
    int length = strlen(input);
    int i, j = 0;

    for (i = 0; i < length; i++) {
        // Count occurrences of the same character
        count = 1;
        while (i < length - 1 && input[i] == input[i + 1]) {
            count++;
            i++;
        }
        // Add character and its count to the output
        j += sprintf(output + j, "%c%d", input[i], count);
    }
    output[j] = '\0'; // Null-terminate the output string
}

// Function to perform run-length decoding
void runLengthDecode(const char *input, char *output) {
    int length = strlen(input);
    int i, j = 0;

    for (i = 0; i < length; i++) {
        char ch = input[i];
        i++;
        int count = 0;

        // Read the full integer following the character
        while (i < length && input[i] >= '0' && input[i] <= '9') {
            count = count * 10 + (input[i] - '0');
            i++;
        }
        // Add the character 'count' times to the output
        for (int k = 0; k < count; k++) {
            output[j++] = ch;
        }
        i--; // Decrement i to balance the outer loop increment
    }
    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    char input[MAX_SIZE];
    char compressed[MAX_COMPRESSED_SIZE];
    char decompressed[MAX_SIZE];

    printf("Enter a string to compress (max %d characters): ", MAX_SIZE - 1);
    fgets(input, MAX_SIZE, stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    // Compress the input string
    runLengthEncode(input, compressed);
    printf("Compressed string: %s\n", compressed);

    // Decompress the compressed string
    runLengthDecode(compressed, decompressed);
    printf("Decompressed string: %s\n", decompressed);

    // Verify correctness
    if(strcmp(input, decompressed) == 0) {
        printf("Success: The decompressed string matches the original.\n");
    } else {
        printf("Error: The decompressed string does not match the original.\n");
    }

    return 0;
}