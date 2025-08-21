//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress the input string using run-length encoding
void compress(char* input, char* output) {
    int i = 0, j = 0;
    char count = 1;

    // Iterate through the input string
    while (input[i]!= '\0') {
        // Count the number of consecutive occurrences of the current character
        while (input[i] == input[i + 1]) {
            count++;
            i++;
        }

        // Encode the current character and its count
        output[j] = input[i];
        j++;
        output[j] = count + '0';
        j++;
        i++;
    }

    // Terminate the output string
    output[j] = '\0';
}

// Function to decompress the input string using run-length encoding
void decompress(char* input, char* output) {
    int i = 0, j = 0;
    char count = input[i] - '0';

    // Iterate through the input string
    while (input[i]!= '\0') {
        // Decode the current character and its count
        output[j] = input[i];
        j++;
        i++;

        // Repeat the current character count times
        while (count-- > 0) {
            output[j] = input[i];
            j++;
            i++;
        }
    }

    // Terminate the output string
    output[j] = '\0';
}

// Main function to demonstrate compression and decompression
int main() {
    char input[100] = "aaabbbbbcc";
    char output[100];

    // Compress the input string
    compress(input, output);
    printf("Compressed string: %s\n", output);

    // Decompress the compressed string
    char decompressed[100];
    decompress(output, decompressed);
    printf("Decompressed string: %s\n", decompressed);

    return 0;
}