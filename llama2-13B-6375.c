//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// Structure to store the compressed data
typedef struct {
    char *data;
    int len;
} compressed_data_t;

// Function to compress the data
compressed_data_t *compress(char *data, int len) {
    // Step 1: Remove repeated characters
    char *ptr = data;
    while (*ptr != '\0') {
        if (*ptr == *(ptr - 1)) {
            // Remove repeated character
            memmove(ptr, ptr + 1, strlen(ptr + 1) + 1);
        }
        ptr++;
    }

    // Step 2: Convert ASCII to Hexadecimal
    char *hex = (char *)calloc(len, 2);
    for (int i = 0; i < len; i++) {
        sprintf(hex + i * 2, "%04x", (unsigned int)data[i]);
    }

    // Step 3: Compress the data using a custom algorithm
    int compression_ratio = 3;
    int compressed_len = 0;
    for (int i = 0; i < len; i++) {
        if (compression_ratio > 0) {
            // Compress the data
            int j = i + (compression_ratio - 1) / 2;
            while (j < len && data[j] == data[i]) {
                j++;
            }
            compressed_len += sprintf(hex + compressed_len, "%04x%04x", (unsigned int)data[i], (unsigned int)data[j]);
            compression_ratio -= j - i;
        }
    }

    // Step 4: Return the compressed data
    compressed_data_t *compressed = (compressed_data_t *)calloc(1, sizeof(compressed_data_t));
    compressed->data = hex;
    compressed->len = compressed_len;
    return compressed;
}

// Function to decompress the data
char *decompress(compressed_data_t *compressed) {
    // Step 1: Convert Hexadecimal to ASCII
    char *data = (char *)calloc(compressed->len, 1);
    for (int i = 0; i < compressed->len; i++) {
        sscanf(compressed->data + i * 2, "%04x", (unsigned int *)&data[i]);
    }

    // Step 2: Remove repeated characters
    char *ptr = data;
    while (*ptr != '\0') {
        if (*ptr == *(ptr - 1)) {
            // Remove repeated character
            memmove(ptr, ptr + 1, strlen(ptr + 1) + 1);
        }
        ptr++;
    }

    // Step 3: Return the decompressed data
    return data;
}

int main() {
    char input[] = "Hello World!";
    int input_len = strlen(input);

    // Compress the data
    compressed_data_t *compressed = compress(input, input_len);

    // Decompress the data
    char *decompressed = decompress(compressed);

    // Print the original and decompressed data
    printf("Original: %s\n", input);
    printf("Decompressed: %s\n", decompressed);

    return 0;
}