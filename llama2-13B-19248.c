//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#define BUFFER_SIZE 1024

// Structure to store the compression state
typedef struct {
    uint32_t buffer[BUFFER_SIZE];
    uint32_t pos;
    uint32_t len;
} compression_state;

// Function to compress a string
void compress(char *input, uint32_t *compressed, uint32_t *len) {
    compression_state state;
    uint32_t i, j, k;

    // Initialize the compression state
    state.pos = 0;
    state.len = 0;
    for (i = 0; i < BUFFER_SIZE; i++) {
        state.buffer[i] = 0;
    }

    // Loop through the input string
    for (i = 0; i < strlen(input); i++) {
        // Check if the current character is a repeat
        for (j = i + 1; j < strlen(input); j++) {
            if (input[i] == input[j]) {
                // If it is, count the number of repeats
                state.buffer[state.pos] = (uint32_t)input[i];
                state.pos++;
                for (k = i + 1; k < j; k++) {
                    state.buffer[state.pos] = (uint32_t)input[k];
                    state.pos++;
                }
                i = j;
                break;
            }
        }
    }

    // Compress the remaining characters
    for (; i < strlen(input); i++) {
        state.buffer[state.pos] = (uint32_t)input[i];
        state.pos++;
    }

    // Store the compressed data
    *compressed = state.buffer;
    *len = state.pos;
}

// Function to decompress the compressed data
void decompress(uint32_t *compressed, uint32_t len, char *output) {
    compression_state state;
    uint32_t i, j;

    // Initialize the decomposition state
    state.pos = 0;
    state.len = 0;
    for (i = 0; i < BUFFER_SIZE; i++) {
        state.buffer[i] = 0;
    }

    // Loop through the compressed data
    for (i = 0; i < len; i++) {
        state.buffer[state.pos] = compressed[i];
        state.pos++;

        // Check if the current character is a repeat
        for (j = state.pos - 1; j > 0; j--) {
            if (state.buffer[j] == state.buffer[state.pos]) {
                // If it is, skip over the repeat
                state.pos++;
                continue;
            }
            break;
        }

        // If the current character is not a repeat, add it to the output
        output[state.len] = state.buffer[state.pos];
        state.len++;
    }

    // Add any remaining characters to the output
    for (; state.pos < BUFFER_SIZE; state.pos++) {
        output[state.len] = state.buffer[state.pos];
        state.len++;
    }
}

int main() {
    char input[] = "AAAAABBBCCCCCCCC";
    uint32_t compressed[BUFFER_SIZE];
    uint32_t len;

    // Compress the input string
    compress(input, compressed, &len);

    // Decompress the compressed data
    char output[len];
    decompress(compressed, len, output);

    // Print the original and decompressed strings
    printf("Original: %s\n", input);
    printf("Decompressed: %s\n", output);

    return 0;
}