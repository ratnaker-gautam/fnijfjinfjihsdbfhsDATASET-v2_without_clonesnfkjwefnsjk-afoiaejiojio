//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the string that can be compressed
#define MAX_STRING_SIZE 10000

// Define a structure to store the compressed string
typedef struct {
    char* compressed;
    int length;
} CompressedString;

// Function to compress a string
CompressedString compressString(char* str) {
    CompressedString compressed;

    // If the string is empty, return an empty string
    if (strlen(str) == 0) {
        compressed.compressed = strdup("");
        compressed.length = 0;
        return compressed;
    }

    // If the string has only one character, return the character
    if (strlen(str) == 1) {
        compressed.compressed = strdup(str);
        compressed.length = 1;
        return compressed;
    }

    // Find the longest substring of consecutive characters
    int maxLength = 0;
    int currentLength = 0;
    int previousChar = 0;
    int i = 0;
    while (i < strlen(str)) {
        if (str[i] == previousChar) {
            currentLength++;
        } else {
            if (currentLength > maxLength) {
                maxLength = currentLength;
            }
            previousChar = str[i];
            currentLength = 1;
        }
        i++;
    }
    if (currentLength > maxLength) {
        maxLength = currentLength;
    }

    // Allocate memory for the compressed string and copy the characters
    compressed.compressed = (char*)malloc(maxLength * sizeof(char));
    compressed.length = maxLength;
    int j = 0;
    for (i = 0; i < strlen(str); i++) {
        if (str[i] == previousChar) {
            compressed.compressed[j] = str[i];
            j++;
        } else {
            compressed.compressed[j] = '\0';
            compressed.compressed[j+1] = str[i];
            j += 2;
        }
        previousChar = str[i];
    }
    compressed.compressed[j] = '\0';

    // Free the original string
    free(str);

    return compressed;
}

// Function to decompress a compressed string
char* decompressString(CompressedString compressed) {
    char* decompressed = (char*)malloc(compressed.length + 1);
    decompressed[compressed.length] = '\0';
    int i = 0;
    int j = 0;
    int previousChar = 0;
    int k = 0;
    while (i < compressed.length) {
        if (compressed.compressed[i] == '\0') {
            decompressed[j] = '\0';
            return decompressed;
        }
        if (compressed.compressed[i] == '\'') {
            j = i + 1;
            k = 0;
            while (j < compressed.length && compressed.compressed[j]!= '\'') {
                decompressed[k] = compressed.compressed[j];
                k++;
                j++;
            }
            decompressed[k] = '\0';
            j++;
        } else {
            decompressed[j] = compressed.compressed[i];
            j++;
        }
        i++;
    }
    return decompressed;
}

// Function to print the compressed string
void printCompressedString(CompressedString compressed) {
    printf("Compressed string: %s\n", compressed.compressed);
}

// Function to print the decompressed string
void printDecompressedString(char* decompressed) {
    printf("Decompressed string: %s\n", decompressed);
}

// Main function
int main() {
    char originalString[] = "This is a test string.";
    CompressedString compressed = compressString(originalString);
    char decompressed[MAX_STRING_SIZE + 1];
    decompressed[MAX_STRING_SIZE] = '\0';
    char* decompressedString = decompressString(compressed);
    printf("Decompressed string: %s\n", decompressedString);
    free(decompressedString);
    printDecompressedString(decompressedString);
    printCompressedString(compressed);
    return 0;
}