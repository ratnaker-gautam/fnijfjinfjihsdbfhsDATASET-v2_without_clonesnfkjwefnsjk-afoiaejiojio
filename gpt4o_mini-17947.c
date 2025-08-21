//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

// Function to compress the input string using Run-Length Encoding
void runLengthEncode(char *input, char *output) {
    int count, i;
    int len = strlen(input);
    output[0] = '\0'; // Initialize output string

    for (i = 0; i < len; i++) {
        // Count occurrences of character
        count = 1;
        while (i < len - 1 && input[i] == input[i + 1]) {
            count++;
            i++;
        }
        // Append character and its count to output
        char buffer[20];
        sprintf(buffer, "%c%d", input[i], count);
        strcat(output, buffer);
    }
}

// Function to decompress a run-length encoded string
void runLengthDecode(char *input, char *output) {
    int i, j = 0;
    int len = strlen(input);

    for (i = 0; i < len; i++) {
        char currentChar = input[i];
        i++;
        int count = 0;

        // Read the numeric part (count)
        while (i < len && input[i] >= '0' && input[i] <= '9') {
            count = count * 10 + (input[i] - '0');
            i++;
        }
        // Append the currentChar count times to output
        for (int k = 0; k < count; k++) {
            output[j++] = currentChar;
        }
        i--; // Adjust for the outer loop increment
    }
    output[j] = '\0'; // Null-terminate the output string
}

// Main function
int main() {
    char input[MAX_SIZE];
    char compressed[MAX_SIZE];
    char decompressed[MAX_SIZE];

    // User input
    printf("Enter a string to compress: ");
    fgets(input, MAX_SIZE, stdin);
    
    // Remove trailing newline if exists
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Compression
    runLengthEncode(input, compressed);
    printf("Compressed: %s\n", compressed);

    // Decompression
    runLengthDecode(compressed, decompressed);
    printf("Decompressed: %s\n", decompressed);
    
    return 0;
}