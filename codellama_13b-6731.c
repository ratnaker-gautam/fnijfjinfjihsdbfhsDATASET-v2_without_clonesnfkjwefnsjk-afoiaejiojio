//Code Llama-13B DATASET v1.0 Category: Compression algorithms ; Style: artistic
// Artistic C Compression Algorithm
#include <stdio.h>
#include <string.h>

// Function to compress a string
void compress(char* input, char* output) {
    int i, j, k;
    char c, prev_c;

    // Initialize variables
    i = 0;
    j = 0;
    k = 0;
    prev_c = 0;

    // Loop through the input string
    while (input[i] != '\0') {
        // Get the current character
        c = input[i];

        // If the current character is the same as the previous character
        if (c == prev_c) {
            // Increment the count of the same character
            k++;
        } else {
            // If the count is greater than 1
            if (k > 1) {
                // Write the previous character and the count
                output[j++] = prev_c;
                output[j++] = k + '0';
            } else {
                // Write the previous character
                output[j++] = prev_c;
            }

            // Reset the count
            k = 1;
        }

        // Update the previous character
        prev_c = c;

        // Increment the index
        i++;
    }

    // If the count is greater than 1
    if (k > 1) {
        // Write the previous character and the count
        output[j++] = prev_c;
        output[j++] = k + '0';
    } else {
        // Write the previous character
        output[j++] = prev_c;
    }

    // Add a null terminator to the output string
    output[j] = '\0';
}

// Function to decompress a string
void decompress(char* input, char* output) {
    int i, j, k;
    char c, count;

    // Initialize variables
    i = 0;
    j = 0;
    k = 0;

    // Loop through the input string
    while (input[i] != '\0') {
        // Get the current character
        c = input[i];

        // If the current character is a digit
        if (c >= '0' && c <= '9') {
            // Get the count
            count = input[i] - '0';

            // Increment the index
            i++;

            // Write the character to the output string count times
            for (k = 0; k < count; k++) {
                output[j++] = c;
            }
        } else {
            // Write the character to the output string
            output[j++] = c;

            // Increment the index
            i++;
        }
    }

    // Add a null terminator to the output string
    output[j] = '\0';
}

int main() {
    char input[100] = "aabcccccaaa";
    char output[100];

    // Compress the input string
    compress(input, output);

    // Print the compressed string
    printf("Compressed string: %s\n", output);

    // Decompress the compressed string
    decompress(output, input);

    // Print the decompressed string
    printf("Decompressed string: %s\n", input);

    return 0;
}