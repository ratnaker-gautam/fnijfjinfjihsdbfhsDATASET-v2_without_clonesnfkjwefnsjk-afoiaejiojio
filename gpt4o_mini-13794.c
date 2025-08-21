//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress the input string using Run-Length Encoding
char* compress(const char* input) {
    int len = strlen(input);
    if (len == 0) return "";

    // Allocate maximum possible size for the compressed string
    char* compressed = (char*)malloc(len * 2 + 1);
    if (!compressed) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    int count = 1;
    int compressedIndex = 0;

    for (int i = 1; i <= len; i++) {
        if (input[i] == input[i - 1]) {
            count++;
        } else {
            compressedIndex += sprintf(compressed + compressedIndex, "%d%c", count, input[i - 1]);
            count = 1;
        }
    }

    return compressed;
}

// Function to decompress a RLE compressed string
char* decompress(const char* compressed) {
    int len = strlen(compressed);
    char* decompressed = (char*)malloc(len * 2 + 1); // each digit can become a number, plus the character
    if (!decompressed) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    int decompressedIndex = 0;
    for (int i = 0; i < len; ) {
        int count = 0;

        // Read the number (could be more than one digit)
        while (i < len && isdigit(compressed[i])) {
            count = count * 10 + (compressed[i] - '0');
            i++;
        }

        char ch = compressed[i];
        for (int j = 0; j < count; j++) {
            decompressed[decompressedIndex++] = ch;
        }
        decompressedIndex++;
        i++;
    }
    decompressed[decompressedIndex] = '\0'; // Null terminate

    return decompressed;
}

// Function to demonstrate compression and decompression
void demo() {
    const char* original = "aaabbbcccddee";
    printf("Original String: %s\n", original);

    char* compressed = compress(original);
    printf("Compressed String: %s\n", compressed);

    char* decompressed = decompress(compressed);
    printf("Decompressed String: %s\n", decompressed);
    
    free(compressed);
    free(decompressed);
}

int main() {
    demo();
    return 0;
}