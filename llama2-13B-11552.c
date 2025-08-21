//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024
#define REPEAT_THRESHOLD 4

// Structure to store the compressed data
typedef struct {
    char *data;
    int len;
} compressed_data_t;

// Function to compress the data
compressed_data_t* compress(char *data, int len) {
    // Step 1: Find the maximum repeat distance
    int max_distance = 0;
    for (int i = 0; i < len; i++) {
        if (data[i] == data[i + 1]) {
            max_distance++;
            if (max_distance > REPEAT_THRESHOLD) {
                // Repeat the previous character 'max_distance' times
                for (int j = 0; j < max_distance; j++) {
                    data[i + j] = data[i];
                }
                len += max_distance - 1;
                i += max_distance - 1;
                break;
            }
        }
    }

    // Step 2: Compress the data using Huffman coding
    int code[256];
    for (int i = 0; i < 256; i++) {
        code[i] = i;
    }
    for (int i = 0; i < len; i++) {
        int j = data[i] - 'a';
        if (j < 0 || j >= 256) {
            continue;
        }
        code[j] = (code[j] << 1) + (i & 1);
    }

    // Step 3: Encode the data using the Huffman code
    compressed_data_t* cd = malloc(sizeof(compressed_data_t));
    cd->data = malloc(len * 2);
    cd->len = len;
    int pos = 0;
    for (int i = 0; i < len; i++) {
        int code_len = code[data[i] - 'a'];
        memcpy(cd->data + pos, &code[data[i] - 'a'], code_len);
        pos += code_len;
    }

    return cd;
}

// Function to decompress the data
char* decompress(compressed_data_t* cd) {
    char* data = cd->data;
    int len = cd->len;
    int pos = 0;

    // Step 1: Decode the data using the Huffman code
    for (int i = 0; i < len; i++) {
        int code_len = data[i];
        if (code_len == 0) {
            break;
        }
        data[pos] = (char)(code_len << 1) + (i & 1);
        pos++;
    }

    // Step 2: Repeat the previous character 'max_distance' times
    int max_distance = 0;
    for (int i = 0; i < len; i++) {
        if (data[i] == data[i + 1]) {
            max_distance++;
            if (max_distance > REPEAT_THRESHOLD) {
                for (int j = 0; j < max_distance; j++) {
                    data[i + j] = data[i];
                }
                len += max_distance - 1;
                i += max_distance - 1;
                break;
            }
        }
    }

    return data;
}

int main() {
    char input[] = "hello world!";
    int len = strlen(input);
    compressed_data_t* cd = compress(input, len);
    char* output = decompress(cd);
    printf("%s\n", output);
    free(cd);
    free(output);
    return 0;
}