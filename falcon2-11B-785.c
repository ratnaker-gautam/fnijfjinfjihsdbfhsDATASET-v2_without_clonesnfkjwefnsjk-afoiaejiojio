//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress a string using a simple dictionary-based algorithm
char* compressString(char* str, int* len) {
    char* compressed = malloc(sizeof(char) * (*len + 1));
    char* p = compressed;
    char* q = str;
    int count = 0;

    while (*q!= '\0') {
        if (count > 0) {
            if (strcmp(p, q) == 0) {
                q++;
                count++;
                continue;
            }
        }

        *p++ = *q++;
        count = 1;
    }

    *p = '\0';
    *len = p - compressed;
    return compressed;
}

// Function to decompress a compressed string using the same algorithm
char* decompressString(char* compressed, int* len) {
    char* decompressed = malloc(sizeof(char) * (*len + 1));
    char* p = decompressed;
    char* q = compressed;
    int count = 0;

    while (*q!= '\0') {
        if (count > 0) {
            if (strcmp(p, q) == 0) {
                q++;
                count++;
                continue;
            }
        }

        *p++ = *q++;
        count = 1;
    }

    *p = '\0';
    *len = p - decompressed;
    return decompressed;
}

int main() {
    // Test the compression and decompression functions
    char* str = "The quick brown fox jumps over the lazy dog";
    int len = strlen(str);

    char* compressed = compressString(str, &len);
    printf("Compressed string: %s\n", compressed);

    char* decompressed = decompressString(compressed, &len);
    printf("Decompressed string: %s\n", decompressed);

    free(compressed);
    free(decompressed);

    return 0;
}