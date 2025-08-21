//Code Llama-13B DATASET v1.0 Category: Compression algorithms ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

int compress(char *input, char *output, int size) {
    // Initialize the output buffer
    char *out = output;

    // Iterate through the input buffer
    for (int i = 0; i < size; i++) {
        // Check if the current character is a duplicate
        if (i > 0 && input[i] == input[i - 1]) {
            // If it is, increment the counter
            int count = 1;
            while (i + 1 < size && input[i] == input[i + 1]) {
                count++;
                i++;
            }

            // Encode the counter
            if (count > 1) {
                *out++ = count;
            }
        } else {
            // If it's not a duplicate, just copy the character
            *out++ = input[i];
        }
    }

    // Return the size of the compressed output
    return out - output;
}

int main() {
    char input[MAX_SIZE];
    char output[MAX_SIZE];

    // Get the input from the user
    printf("Enter the string to compress: ");
    fgets(input, MAX_SIZE, stdin);

    // Compress the input
    int compressedSize = compress(input, output, strlen(input));

    // Print the compressed output
    printf("Compressed string: %s\n", output);
    printf("Compressed size: %d\n", compressedSize);

    return 0;
}