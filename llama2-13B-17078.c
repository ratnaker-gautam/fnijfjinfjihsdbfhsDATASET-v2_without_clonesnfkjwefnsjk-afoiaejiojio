//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024

// Structure to hold the compressed data
typedef struct {
    char *data;
    int len;
} compressed_data_t;

// Function to compress the data
compressed_data_t *compress(const char *input_data, int input_len) {
    // Step 1: Create a histogram of the input data
    int histogram[256];
    for (int i = 0; i < 256; i++) {
        histogram[i] = 0;
    }
    for (int i = 0; i < input_len; i++) {
        histogram[input_data[i] - 'a']++;
    }

    // Step 2: Find the most frequent character
    int most_frequent_char = -1;
    int most_frequent_count = 0;
    for (int i = 0; i < 256; i++) {
        if (histogram[i] > most_frequent_count) {
            most_frequent_char = i;
            most_frequent_count = histogram[i];
        }
    }

    // Step 3: Replace the most frequent character with a reference
    compressed_data_t *compressed = (compressed_data_t *)malloc(sizeof(compressed_data_t));
    compressed->data = (char *)malloc(input_len * 2);
    compressed->len = input_len;

    int ref_char_index = most_frequent_char;
    int ref_char_count = most_frequent_count;

    for (int i = 0; i < input_len; i++) {
        if (input_data[i] == most_frequent_char) {
            compressed->data[i * 2] = ref_char_index + 'a';
            compressed->data[i * 2 + 1] = ref_char_count;
        } else {
            compressed->data[i * 2] = input_data[i];
            compressed->data[i * 2 + 1] = 0;
        }
    }

    return compressed;
}

// Function to decompress the data
compressed_data_t *decompress(const char *compressed_data, int compressed_len) {
    // Step 1: Find the reference character and its count
    int ref_char_index = 0;
    int ref_char_count = 0;
    for (int i = 0; i < compressed_len; i++) {
        if (compressed_data[i] == 'a' + ref_char_index) {
            ref_char_count = compressed_data[i + 1] - '0';
            break;
        }
    }

    // Step 2: Replace the reference character with the original character
    compressed_data_t *decompressed = (compressed_data_t *)malloc(sizeof(compressed_data_t));
    decompressed->data = (char *)malloc(compressed_len);
    decompressed->len = compressed_len;

    int curr_index = 0;
    for (int i = 0; i < compressed_len; i++) {
        if (compressed_data[i] == 'a' + ref_char_index) {
            decompressed->data[curr_index++] = ref_char_index + 'a';
            decompressed->data[curr_index++] = ref_char_count;
        } else {
            decompressed->data[curr_index++] = compressed_data[i];
        }
    }

    return decompressed;
}

int main() {
    char input_data[] = "The quick brown fox jumps over the lazy dog";
    int input_len = strlen(input_data);

    compressed_data_t *compressed = compress(input_data, input_len);
    printf("Compressed data: %s\n", compressed->data);

    compressed_data_t *decompressed = decompress(compressed->data, compressed->len);
    printf("Decompressed data: %s\n", decompressed->data);

    free(compressed);
    free(decompressed);

    return 0;
}