//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define REPEAT_FACTOR 2

// Structure to hold the compressed data
typedef struct {
    char *data;
    int len;
} compressed_data_t;

// Function to compress data using run-length encoding
compressed_data_t* compress(char *data, int len) {
    int i, j, run_len, repeat_count;
    compressed_data_t *compressed;

    // Allocate memory for the compressed data
    compressed = (compressed_data_t*)calloc(1, sizeof(compressed_data_t));

    // Initialize the compressed data to NULL
    compressed->data = NULL;
    compressed->len = 0;

    // Iterate through the input data
    for (i = 0; i < len; i++) {
        // Find the repeat count of the current character
        repeat_count = 1;
        for (j = i + 1; j < len; j++) {
            if (data[j] == data[i]) {
                repeat_count++;
            } else {
                break;
            }
        }

        // Calculate the run length
        run_len = i - repeat_count + 1;

        // Add the run length to the compressed data
        if (compressed->len + run_len > BUFFER_SIZE) {
            // If the run length exceeds the buffer size, start a new run
            compressed->data = realloc(compressed->data, (compressed->len + run_len) * sizeof(char));
            memcpy(compressed->data + compressed->len, data + i, run_len * sizeof(char));
            compressed->len += run_len;
        } else {
            // Otherwise, add the run length to the current run
            memcpy(compressed->data + compressed->len, data + i, run_len * sizeof(char));
            compressed->len += run_len;
        }
    }

    // Return the compressed data
    return compressed;
}

// Function to decompress data using run-length decoding
void decompress(compressed_data_t *compressed) {
    int i, j, run_len, repeat_count;

    // Iterate through the compressed data
    for (i = 0; i < compressed->len; i++) {
        // Find the repeat count of the current character
        repeat_count = 1;
        for (j = i + 1; j < compressed->len; j++) {
            if (compressed->data[j] == compressed->data[i]) {
                repeat_count++;
            } else {
                break;
            }
        }

        // Calculate the run length
        run_len = i - repeat_count + 1;

        // Decompress the run length
        for (j = 0; j < run_len; j++) {
            compressed->data[i + j] = compressed->data[i];
        }
    }
}

int main() {
    char input[] = "Hello, world!";
    int len = strlen(input);

    // Compress the input data
    compressed_data_t *compressed = compress(input, len);

    // Print the compressed data
    printf("Compressed data: %s\n", compressed->data);

    // Decompress the compressed data
    decompress(compressed);

    // Print the decompressed data
    printf("Decompressed data: %s\n", input);

    // Free the compressed data
    free(compressed->data);

    return 0;
}