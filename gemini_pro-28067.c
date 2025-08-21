//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom compression algorithm function
char* compress(char *input) {
    int input_len = strlen(input);
    int output_len = 0;

    // Count consecutive character occurrences
    int char_counts[256] = {0};
    for (int i = 0; i < input_len; i++) {
        char_counts[input[i]]++;
    }

    // Calculate output length
    for (int i = 0; i < 256; i++) {
        if (char_counts[i] > 0) {
            output_len += 2; // 1 byte for character, 1 byte for count
            if (char_counts[i] > 127) {
                output_len++; // Extra byte for extended count if required
            }
        }
    }

    // Allocate output buffer
    char *output = malloc(sizeof(char) * output_len);

    // Compress input
    int output_index = 0;
    for (int i = 0; i < 256; i++) {
        if (char_counts[i] > 0) {
            output[output_index++] = i;

            int count = char_counts[i];
            if (count <= 127) {
                output[output_index++] = count;
            } else {
                output[output_index++] = 128 | (count & 0x7F);
                output[output_index++] = count >> 7;
            }
        }
    }

    return output;
}

// Custom decompression algorithm function
char* decompress(char *input) {
    int input_len = strlen(input);
    int output_len = 0;

    // Calculate output length
    for (int i = 0; i < input_len; i += 2) {
        int count = input[i + 1];
        if (count < 128) {
            output_len += count;
        } else {
            count = ((count & 0x7F) << 7) | input[i + 2];
            output_len += count;
        }
    }

    // Allocate output buffer
    char *output = malloc(sizeof(char) * output_len);

    // Decompress input
    int output_index = 0;
    for (int i = 0; i < input_len;) {
        char character = input[i++];

        int count = input[i++];
        if (count < 128) {
            memset(&output[output_index], character, count);
            output_index += count;
        } else {
            count = ((count & 0x7F) << 7) | input[i++];
            memset(&output[output_index], character, count);
            output_index += count;
        }
    }

    return output;
}

// Test the compression and decompression functions
int main() {
    char *input = "This is a test string for compression.";

    // Compress the input
    char *compressed = compress(input);

    // Print the compressed string
    printf("Compressed String: %s\n", compressed);

    // Decompress the compressed string
    char *decompressed = decompress(compressed);

    // Print the decompressed string
    printf("Decompressed String: %s\n", decompressed);

    free(compressed);
    free(decompressed);

    return 0;
}