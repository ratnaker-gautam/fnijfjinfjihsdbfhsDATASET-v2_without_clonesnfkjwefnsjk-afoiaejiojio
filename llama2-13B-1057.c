//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024

// Compression function
void compress(char *input, int len, char *output) {
    int i, j, k, flag = 0;
    int count = 0;
    char c, prev_c;

    // Step 1: Remove redundant whitespace
    for (i = 0; i < len; i++) {
        c = input[i];
        if (isspace(c)) {
            if (count > 0) {
                output[count++] = c;
            }
        } else {
            count = 0;
        }
    }

    // Step 2: Compress runs of identical characters
    for (i = 0; i < len; i++) {
        c = input[i];
        if (i > 0) {
            prev_c = input[i - 1];
            if (c == prev_c) {
                if (count > 0) {
                    output[count++] = c;
                }
                count++;
            } else {
                count = 0;
            }
        }
    }

    // Step 3: Compress consecutive runs of identical characters
    for (i = 0; i < len; i++) {
        c = input[i];
        if (i > 0) {
            prev_c = input[i - 1];
            if (c == prev_c) {
                if (count > 0) {
                    output[count++] = c;
                }
                count++;
            } else if (count > 0) {
                output[count++] = c;
            }
        }
    }

    // Step 4: Compress repeated characters
    for (i = 0; i < len; i++) {
        c = input[i];
        if (count > 0 && c == output[count - 1]) {
            count++;
        } else {
            count = 0;
        }
    }

    // Step 5: Compress remaining characters
    for (i = 0; i < len; i++) {
        c = input[i];
        if (count > 0) {
            output[count++] = c;
        }
    }

    // Step 6: Output compressed data
    for (i = 0; i < count; i++) {
        output[i] = '0' + (char)((int)output[i] << 2);
    }
}

// Decompression function
void decompress(char *compressed, int len, char *output) {
    int i, j, k, flag = 0;
    int count = 0;
    char c, prev_c;

    // Step 1: Extract compressed data
    for (i = 0; i < len; i++) {
        c = compressed[i];
        if (c >= '0' && c <= '9') {
            count = (count << 2) + (c - '0');
        } else {
            count = 0;
        }
    }

    // Step 2: Decompress runs of identical characters
    for (i = 0; i < len; i++) {
        c = compressed[i];
        if (i > 0) {
            prev_c = compressed[i - 1];
            if (c == prev_c) {
                if (count > 0) {
                    output[count++] = c;
                }
                count++;
            } else {
                count = 0;
            }
        }
    }

    // Step 3: Decompress consecutive runs of identical characters
    for (i = 0; i < len; i++) {
        c = compressed[i];
        if (i > 0) {
            prev_c = compressed[i - 1];
            if (c == prev_c) {
                if (count > 0) {
                    output[count++] = c;
                }
                count++;
            } else if (count > 0) {
                output[count++] = c;
            }
        }
    }

    // Step 4: Decompress repeated characters
    for (i = 0; i < len; i++) {
        c = compressed[i];
        if (count > 0 && c == output[count - 1]) {
            count++;
        } else {
            count = 0;
        }
    }

    // Step 5: Decompress remaining characters
    for (i = 0; i < len; i++) {
        c = compressed[i];
        if (count > 0) {
            output[count++] = c;
        }
    }
}

int main() {
    char input[] = "Hello World!";
    char compressed[MAX_LEN];
    char output[MAX_LEN];
    int len = strlen(input);

    // Compress the input data
    compress(input, len, compressed);

    // Decompress the compressed data
    decompress(compressed, len, output);

    // Print the original and decompressed data
    printf("Original: %s\n", input);
    printf("Decompressed: %s\n", output);

    return 0;
}