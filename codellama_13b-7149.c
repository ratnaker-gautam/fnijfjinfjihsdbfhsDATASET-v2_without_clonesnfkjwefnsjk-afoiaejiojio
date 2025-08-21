//Code Llama-13B DATASET v1.0 Category: Compression algorithms ; Style: multivariable
// Example of a multivariable style compression algorithm in C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress a string
void compress(char *input, char *output) {
    int i, j;
    int n = strlen(input);
    int k = 0;
    char c;

    // Loop through the input string and check for repeating characters
    for (i = 0; i < n; i++) {
        c = input[i];
        for (j = i + 1; j < n; j++) {
            if (input[j] == c) {
                k++;
            } else {
                break;
            }
        }

        // If the character repeats more than once, add the count to the output string
        if (k > 1) {
            output[k - 1] = c;
            output[k] = '\0';
        }

        // Move to the next character
        i += k - 1;
        k = 0;
    }
}

// Function to decompress a string
void decompress(char *input, char *output) {
    int i, j;
    int n = strlen(input);
    char c;

    // Loop through the input string and check for repeating characters
    for (i = 0; i < n; i++) {
        c = input[i];
        for (j = 0; j < c - '0'; j++) {
            output[i] = c;
        }
    }
}

int main() {
    char input[] = "aabbbccccccddd";
    char output[100];

    // Compress the input string
    compress(input, output);
    printf("Compressed string: %s\n", output);

    // Decompress the output string
    decompress(output, input);
    printf("Decompressed string: %s\n", input);

    return 0;
}