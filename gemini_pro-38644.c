//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our valiant Compresser
void compress(char* input, char* output) {
    int count = 0;
    char prev = '\0';
    *output++ = *input++;

    while (*input) {
        if (*input == prev) {
            count++;
        } else {
            if (count > 1) {
                *output++ = count - 1;
            }
            *output++ = prev;
            count = 1;
        }

        prev = *input;
        *input++;
    }

    if (count > 1) {
        *output++ = count - 1;
    }
    *output++ = prev;
    *output++ = '\0';
}

// Our clever Decompresser
void decompress(char* input, char* output) {
    *output++ = *input++;

    while (*input) {
        if (*input >= 1) {
            int count = *input + 1;
            char prev = *(input - 1);
            while (count--) {
                *output++ = prev;
            }
            input++;
        } else {
            *output++ = *input++;
        }
    }

    *output++ = '\0';
}

int main() {
    char input[] = "AABBCCDDDEEEEFFFFFFGGGGGHHHH";
    char compressed[strlen(input) + 1];
    char decompressed[strlen(input) + 1];

    printf("Original String: %s\n", input);

    // Compress the string
    compress(input, compressed);
    printf("Compressed String: %s\n", compressed);

    // Decompress the string
    decompress(compressed, decompressed);
    printf("Decompressed String: %s\n", decompressed);

    return 0;
}