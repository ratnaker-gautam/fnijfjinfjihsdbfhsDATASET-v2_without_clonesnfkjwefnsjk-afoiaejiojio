//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Radiation hardened string compression algorithm
char *compress(char *input) {
    char *output = malloc(strlen(input) / 2 + 1);
    int i, j, count;

    for (i = 0, j = 0, count = 1; input[i]; i++) {
        if (input[i] == input[i + 1]) {
            count++;
        } else {
            output[j++] = input[i];
            if (count > 1) {
                output[j++] = '0' + count;
                count = 1;
            }
        }
    }
    output[j] = '\0';
    return output;
}

// Decontamination routine for decompressing
char *decompress(char *input) {
    char *output = malloc(strlen(input) * 2 + 1);
    int i, j, count;

    for (i = 0, j = 0, count = 0; input[i]; i++) {
        if (input[i] >= '0' && input[i] <= '9') {
            count = input[i] - '0';
        } else {
            for (; count > 0; count--) {
                output[j++] = input[i];
            }
        }
    }
    output[j] = '\0';
    return output;
}

int main() {
    char *input = "This is a test message";
    char *compressed = compress(input);
    char *decompressed = decompress(compressed);

    printf("Original message: %s\n", input);
    printf("Compressed message: %s\n", compressed);
    printf("Decompressed message: %s\n", decompressed);

    free(compressed);
    free(decompressed);
    return 0;
}