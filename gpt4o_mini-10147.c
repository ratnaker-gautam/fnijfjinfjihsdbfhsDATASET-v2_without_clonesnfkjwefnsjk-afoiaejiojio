//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform RLE compression
char* RLECompress(const char* input) {
    int len = strlen(input);
    if (len == 0) return "";

    // Allocate memory for the worst-case scenario
    char* compressed = (char*)malloc(2 * len + 1);
    if (!compressed) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }

    int count = 1;
    int index = 0;

    // Traverse the input string
    for (int i = 1; i <= len; i++) {
        if (input[i] == input[i - 1]) {
            count++;
        } else {
            index += sprintf(compressed + index, "%c%d", input[i - 1], count);
            count = 1; // reset count for the next new character
        }
    }

    compressed[index] = '\0'; // Null-terminate the compressed string
    return compressed;
}

// Function to perform RLE decompression
char* RLEDecompress(const char* compressed) {
    int len = strlen(compressed);
    // Allocate maximum possible size (in terms of original length)
    char* decompressed = (char*)malloc(2 * len);
    if (!decompressed) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }

    int index = 0;

    for (int i = 0; i < len; i++) {
        char ch = compressed[i];
        i++;
        int count = compressed[i] - '0'; // Convert char to int

        // Handling possible multi-digit numbers
        while (i + 1 < len && compressed[i + 1] >= '0' && compressed[i + 1] <= '9') {
            i++;
            count = count * 10 + (compressed[i] - '0');
        }

        // Expand the character into the decompressed output
        for (int j = 0; j < count; j++) {
            decompressed[index++] = ch;
        }
    }

    decompressed[index] = '\0'; // Null-terminate the decompressed string
    return decompressed;
}

int main() {
    const char* testString = "aaabbbccdeeeeee";
    printf("Original string: %s\n", testString);

    char* compressedString = RLECompress(testString);
    printf("Compressed string: %s\n", compressedString);

    char* decompressedString = RLEDecompress(compressedString);
    printf("Decompressed string: %s\n", decompressedString);

    // Free allocated memory
    free(compressedString);
    free(decompressedString);

    return 0;
}