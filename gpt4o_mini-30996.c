//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

// Function to perform Run-Length Encoding
void run_length_encode(const char *input, char *output) {
    int length = strlen(input);
    int count, i;
    char last_char = input[0];
    count = 1;
    
    // Initialize output
    output[0] = '\0';

    for (i = 1; i <= length; i++) {
        if (input[i] == last_char) {
            count++;
        } else {
            // Append last character and its count to output
            char buffer[20]; // Temporary buffer to hold count
            sprintf(buffer, "%c%d", last_char, count);
            strcat(output, buffer);

            // Update last_char and count
            last_char = input[i];
            count = 1;
        }
    }
}

// Function to perform Run-Length Decoding
void run_length_decode(const char *input, char *output) {
    int length = strlen(input);
    int i, j = 0;

    for (i = 0; i < length;) {
        char ch = input[i++];
        int count = 0;

        // Extracting the count of occurrences
        while (i < length && input[i] >= '0' && input[i] <= '9') {
            count = count * 10 + (input[i] - '0');
            i++;
        }

        // Repeat character 'count' times
        for (int k = 0; k < count; k++) {
            output[j++] = ch;
        }
    }

    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    char input[MAX_SIZE];
    char compressed[MAX_SIZE];
    char decompressed[MAX_SIZE];

    // Get user input
    printf("Enter a string to compress (max %d characters): ", MAX_SIZE - 1);
    fgets(input, MAX_SIZE, stdin);

    // Remove newline character from input if present
    input[strcspn(input, "\n")] = '\0';

    // Compress the input using RLE
    run_length_encode(input, compressed);
    printf("Compressed: %s\n", compressed);

    // Decompress the compressed string
    run_length_decode(compressed, decompressed);
    printf("Decompressed: %s\n", decompressed);

    // Compare original and decompressed strings
    if (strcmp(input, decompressed) == 0) {
        printf("Successfully verified: original and decompressed strings match.\n");
    } else {
        printf("Verification failed: original and decompressed strings do not match.\n");
    }

    return 0;
}