//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress a string using RLE (Run Length Encoding)
void compress_string(char* input, char* output, int* output_size) {
    int count = 0, i = 0, j = 0;
    char* buffer = (char*)malloc(sizeof(char) * 256);

    while (input[i]!= '\0') {
        if (input[i]!= input[i + 1]) {
            // Write the current character to the output string
            output[j++] = input[i++];
            // Update the count
            count++;
        } else {
            // Update the count
            count++;
        }
    }

    // Write the last character to the output string
    output[j++] = input[i];

    // Write the count to the output string
    output[j++] = (char)count;

    // Update the output size
    *output_size = j;
}

// Function to decompress a string using RLE
void decompress_string(char* input, char* output, int* output_size) {
    int count = 0, i = 0, j = 0;
    char* buffer = (char*)malloc(sizeof(char) * 256);

    while (input[i]!= '\0') {
        count = input[i++] - '0';

        while (count--) {
            output[j++] = input[i++];
        }
    }

    // Update the output size
    *output_size = j;
}

int main() {
    char input[] = "aabbbcccc";
    char output[256];
    int output_size = 0;

    compress_string(input, output, &output_size);

    printf("Compressed string: %s\n", output);
    printf("Output size: %d\n", output_size);

    decompress_string(output, output, &output_size);

    printf("Decompressed string: %s\n", output);
    printf("Output size: %d\n", output_size);

    return 0;
}