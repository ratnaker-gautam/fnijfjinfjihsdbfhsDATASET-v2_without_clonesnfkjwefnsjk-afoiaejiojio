//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform Run-Length Encoding (Compression)
char* rle_compress(const char* input) {
    int length = strlen(input);
    char* compressed = (char*)malloc(2 * length + 1); // Maximum size of compressed data
    if (!compressed) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    int count = 1;
    int j = 0;

    for (int i = 1; i <= length; i++) {
        if (i < length && input[i] == input[i - 1]) {
            count++;
        } else {
            compressed[j++] = input[i - 1];
            compressed[j++] = count + '0';
            count = 1;
        }
    }
    compressed[j] = '\0';

    return compressed;
}

// Function to perform Run-Length Decoding (Decompression)
char* rle_decompress(const char* input) {
    int length = strlen(input);
    char* decompressed = (char*)malloc(length * 10 + 1); // Maximum size of decompressed data
    if (!decompressed) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    int j = 0;

    for (int i = 0; i < length; i += 2) {
        char character = input[i];
        int count = input[i + 1] - '0';

        for (int k = 0; k < count; k++) {
            decompressed[j++] = character;
        }
    }
    decompressed[j] = '\0';

    return decompressed;
}

// Function to test the compression and decompression
void test_rle() {
    char input[] = "aaabbbcccddeeee";
    printf("Original: %s\n", input);

    char* compressed = rle_compress(input);
    printf("Compressed: %s\n", compressed);

    char* decompressed = rle_decompress(compressed);
    printf("Decompressed: %s\n", decompressed);

    // Freeing allocated memory
    free(compressed);
    free(decompressed);
}

int main() {
    test_rle();
    return 0;
}