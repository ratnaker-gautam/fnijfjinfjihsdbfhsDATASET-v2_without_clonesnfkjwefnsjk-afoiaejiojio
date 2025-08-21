//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

void compress(char *input, int input_size, char *output, int *output_size) {
    int i, j, k, l;
    int freq[256];
    int offset[256];
    int current = 0;

    // Initialize frequency array
    for (i = 0; i < 256; i++) {
        freq[i] = 0;
    }

    // Scan input string and calculate frequency of each character
    for (i = 0; i < input_size; i++) {
        freq[input[i]]++;
    }

    // Initialize output buffer
    *output_size = 0;
    output[0] = '\0';

    // Compression loop
    for (i = 0; i < input_size; i++) {
        // If current character is not in the dictionary, add it to the dictionary and count its frequency
        if (freq[input[i]] == 0) {
            freq[input[i]] = 1;
            offset[input[i]] = current;
            current++;
        }

        // If current character is already in the dictionary, use its index in the dictionary to represent it
        else {
            output[(*output_size)++] = offset[input[i]] + 'a';
        }
    }

    // Efficiency improvement step: use a single byte to represent multiple characters
    for (j = 0; j < 256; j++) {
        if (freq[j] > 1) {
            for (k = 0; k < freq[j]; k++) {
                output[(*output_size)++] = (char)j + 'a';
            }
        }
    }
}

int main() {
    char input[] = "Hello, World!";
    int input_size = strlen(input);
    char output[BUFFER_SIZE];
    int output_size = 0;

    compress(input, input_size, output, &output_size);

    printf("Compressed string: %s\n", output);

    return 0;
}