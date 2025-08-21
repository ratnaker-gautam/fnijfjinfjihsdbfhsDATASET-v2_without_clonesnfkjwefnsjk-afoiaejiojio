//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

// Function to compress a string using RLE (Run-Length Encoding)
char *compressRLE(char *str) {
    int len = strlen(str);
    char *compressed = malloc(len * 2 + 1); // Allocate double the space for worst case (all characters are unique)
    int i, j, count;
    j = 0;
    for (i = 0; i < len; i++) {
        count = 1;
        while (i + 1 < len && str[i] == str[i + 1]) {
            i++;
            count++;
        }
        compressed[j++] = str[i];
        compressed[j++] = count + '0'; // Convert count to ASCII character
    }
    compressed[j] = '\0';
    return compressed;
}

// Function to decompress a string compressed using RLE
char *decompressRLE(char *compressed) {
    int len = strlen(compressed);
    char *decompressed = malloc(len * 2 + 1); // Allocate double the space for worst case (all characters are unique)
    int i, j, count;
    j = 0;
    for (i = 0; i < len; i += 2) {
        count = compressed[i + 1] - '0'; // Convert ASCII character to integer
        while (count > 0) {
            decompressed[j++] = compressed[i];
            count--;
        }
    }
    decompressed[j] = '\0';
    return decompressed;
}

int main() {
    char *str = "AAABBBCCCDDDDEEEFFF";
    printf("Original string: %s\n", str);

    // Compress the string using RLE
    char *compressed = compressRLE(str);
    printf("Compressed string: %s\n", compressed);

    // Decompress the string using RLE
    char *decompressed = decompressRLE(compressed);
    printf("Decompressed string: %s\n", decompressed);

    // Free the allocated memory
    free(compressed);
    free(decompressed);

    return 0;
}