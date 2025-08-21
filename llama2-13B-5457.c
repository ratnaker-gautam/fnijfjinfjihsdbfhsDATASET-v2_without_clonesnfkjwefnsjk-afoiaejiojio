//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store compression data
typedef struct {
    char *original; // Original string
    char *compressed; // Compressed string
    size_t length; // Original string length
    size_t compression_ratio; // Compression ratio
} compression_data_t;

// Compression function
void compress(compression_data_t *data) {
    // Step 1: Remove redundant characters
    char *new_str = data->original;
    size_t i, j;
    for (i = 0; i < strlen(new_str); i++) {
        if (i == 0 || new_str[i] != new_str[i - 1]) {
            data->compressed[j++] = new_str[i];
        }
    }
    data->length = j;

    // Step 2: Replace consecutive identical characters with a single character
    for (i = 0; i < strlen(data->compressed); i++) {
        if (i == 0 || data->compressed[i] != data->compressed[i - 1]) {
            continue;
        }
        for (j = i + 1; j < strlen(data->compressed); j++) {
            if (data->compressed[j] == data->compressed[i]) {
                data->compressed[i] = data->compressed[j];
                break;
            }
        }
    }

    // Step 3: Count the number of repeated characters
    size_t repeated_chars = 0;
    for (i = 0; i < strlen(data->compressed); i++) {
        if (data->compressed[i] == data->compressed[i - 1]) {
            repeated_chars++;
        }
    }

    // Step 4: Update the compression ratio
    data->compression_ratio = 100 * (repeated_chars / data->length);
}

// Decompression function
void decompress(compression_data_t *data) {
    // Step 1: Remove repeated characters
    char *new_str = data->compressed;
    size_t i, j;
    for (i = 0; i < strlen(new_str); i++) {
        if (new_str[i] == new_str[i - 1]) {
            new_str[j++] = new_str[i];
        }
    }
    data->length = j;

    // Step 2: Reconstruct the original string
    for (i = 0; i < strlen(new_str); i++) {
        data->original[i] = new_str[i];
    }
}

int main() {
    // Example usage
    compression_data_t data;
    data.original = "Hello World!";
    data.length = strlen(data.original);
    compress(&data);
    printf("Compressed string: %s\n", data.compressed);
    decompress(&data);
    printf("Original string: %s\n", data.original);
    return 0;
}