//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// Structure to hold the compressed data
typedef struct {
    int length;
    char data[BUFFER_SIZE];
} compressed_data;

// Function to compress the data
compressed_data* compress(char* data, int length) {
    // Step 1: Remove all duplicate characters
    int i, j;
    char dup[256];
    memset(dup, 0, sizeof(dup));
    for (i = 0; i < length; i++) {
        if (dup[data[i]] == 0) {
            dup[data[i]] = 1;
        }
    }
    for (i = 0; i < 256; i++) {
        if (dup[i] > 0) {
            for (j = 0; j < dup[i]; j++) {
                data[j + i] = i;
            }
        }
    }

    // Step 2: Replace all runs of consecutive duplicates with a single duplicate
    int k;
    char* p = data;
    char* q = data;
    while (*p) {
        if (*p == *q) {
            p++;
            q++;
            while (*p == *q) {
                p++;
                q++;
            }
            *q = *p;
        } else {
            *q = *p;
            p++;
            q++;
        }
    }

    // Step 3: Compress the data using Huffman coding
    int huffman[256];
    int huffman_len = 0;
    for (i = 0; i < 256; i++) {
        if (dup[i] > 0) {
            huffman[huffman_len++] = i;
        }
    }
    int* codes = (int*)calloc(huffman_len, sizeof(int));
    int code = 0;
    for (i = 0; i < 256; i++) {
        if (dup[i] > 0) {
            codes[i] = code;
            code++;
        }
    }
    for (i = 0; i < length; i++) {
        int j = data[i] - 'a';
        if (j < 0 || j >= huffman_len) {
            continue;
        }
        data[i] = codes[j];
    }

    // Step 4: Store the compressed data
    compressed_data* cd = (compressed_data*)calloc(1, sizeof(compressed_data));
    cd->length = length;
    memcpy(cd->data, data, length);
    return cd;
}

// Function to decompress the data
char* decompress(compressed_data* cd) {
    int length = cd->length;
    char* data = cd->data;

    // Step 1: Decode the data using Huffman coding
    int* codes = (int*)calloc(cd->length, sizeof(int));
    int code = 0;
    for (int i = 0; i < length; i++) {
        int j = data[i] - 'a';
        if (j < 0 || j >= cd->length) {
            continue;
        }
        codes[i] = code;
        code++;
    }
    char* decoded = (char*)calloc(length, sizeof(char));
    for (int i = 0; i < length; i++) {
        decoded[i] = (char)codes[i];
    }

    // Step 2: Reconstruct the original data
    char* p = decoded;
    char* q = decoded;
    while (*p) {
        if (*p == *q) {
            p++;
            q++;
            while (*p == *q) {
                p++;
                q++;
            }
            *q = *p;
        } else {
            *q = *p;
            p++;
            q++;
        }
    }

    // Free the memory
    free(codes);
    free(decoded);

    return decoded;
}

int main() {
    char input[] = "The quick brown fox jumps over the lazy dog";
    int length = strlen(input);
    compressed_data* cd = compress(input, length);
    char* decoded = decompress(cd);
    printf("Original: %s\nCompressed: %s\nDecompressed: %s\n", input, cd->data, decoded);
    free(cd);
    free(decoded);
    return 0;
}