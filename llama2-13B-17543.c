//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

void compress(char *input, int input_len, char *output) {
    int i, j, k, l;
    int freq[256];
    int curr_freq[256];
    int next_freq[256];
    int bits[256];
    int cur_bit = 0;
    int cur_freq = 0;

    // Initialize frequency arrays
    for (i = 0; i < 256; i++) {
        freq[i] = 0;
        curr_freq[i] = 0;
        next_freq[i] = 0;
        bits[i] = 0;
    }

    // Iterate over input string
    for (i = 0; i < input_len; i++) {
        // Update frequency arrays
        freq[input[i]]++;
        curr_freq[input[i]]++;

        // Check for repeats
        if (curr_freq[input[i]] > 1) {
            // Calculate next frequency
            next_freq[input[i]] = freq[input[i]] - 1;

            // Update bits array
            bits[input[i]] = (next_freq[input[i]] << cur_bit) + (bits[input[i]] << (cur_bit - 1));

            // Increment bit counter
            cur_bit++;
        }
    }

    // Initialize output buffer
    int output_len = 0;

    // Iterate over frequency arrays
    for (i = 0; i < 256; i++) {
        // Check if current character is a repeat
        if (freq[i] > 0) {
            // Calculate repeat length
            int repeat_len = freq[i] - curr_freq[i];

            // Calculate compressed length
            int compressed_len = (repeat_len << 1) + (bits[i] >> 1);

            // Add repeat to output buffer
            for (j = 0; j < repeat_len; j++) {
                output[output_len + j] = i;
            }

            // Add compressed length to output buffer
            output[output_len + repeat_len] = (char)compressed_len;

            // Increment output length
            output_len += repeat_len + 1;
        }
    }

    // Add ending marker to output buffer
    output[output_len] = 0;
}

int main() {
    char input[] = "Hello World!";
    int input_len = strlen(input);
    char output[BUFFER_SIZE];

    compress(input, input_len, output);

    printf("Compressed string: %s\n", output);

    return 0;
}