//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024

// Structure to store the compressed data
typedef struct {
    char *data;
    int len;
} compressed_data_t;

// Function to compress the data
compressed_data_t* compress(const char *data, int len) {
    // Step 1: Remove consecutive duplicates
    char *p = data;
    while (*p++ = *data++) {
        if (*data == *p) {
            len--;
        }
    }

    // Step 2: Replace runs of duplicates with a single duplicate
    p = data;
    while (*p++ = *data++) {
        if (*data == *p) {
            int count = 1;
            while (*(p + count) == *data) {
                count++;
            }
            *p = *data;
            len -= count;
            data++;
        }
    }

    // Step 3: Compress the data using Huffman coding
    int freq[256];
    memset(freq, 0, sizeof(freq));
    for (int i = 0; i < len; i++) {
        freq[data[i]]++;
    }

    int huffman_codes[256];
    for (int i = 0; i < 256; i++) {
        huffman_codes[i] = -1;
    }

    for (int i = 0; i < 256; i++) {
        if (freq[i]) {
            huffman_codes[i] = i;
        }
    }

    compressed_data_t *cd = malloc(sizeof(compressed_data_t));
    cd->data = malloc(len * sizeof(char));
    cd->len = len;

    int current = 0;
    for (int i = 0; i < len; i++) {
        if (huffman_codes[data[i]] != -1) {
            cd->data[current++] = huffman_codes[data[i]];
        } else {
            cd->data[current++] = data[i];
        }
    }

    return cd;
}

// Function to decompress the data
char* decompress(const compressed_data_t *cd) {
    char *data = malloc(cd->len * sizeof(char));
    int len = 0;

    for (int i = 0; i < cd->len; i++) {
        if (cd->data[i] == -1) {
            data[len++] = cd->data[i];
        } else {
            int j = cd->data[i] - '0';
            data[len++] = j + '0';
        }
    }

    return data;
}

int main() {
    char data[] = "The quick brown fox jumps over the lazy dog";
    int len = strlen(data);

    compressed_data_t *cd = compress(data, len);
    char *decompressed = decompress(cd);

    printf("%s\n", decompressed);

    free(cd->data);
    free(cd);
    return 0;
}