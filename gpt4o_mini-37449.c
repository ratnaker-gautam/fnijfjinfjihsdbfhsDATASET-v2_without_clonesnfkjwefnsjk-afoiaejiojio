//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 1024

// structure to hold the compressed data
typedef struct {
    char character;
    int frequency;
} CompressedData;

// Function to compress a string using a simple run-length encoding algorithm
void compressString(const char *input, CompressedData *output, int *outputSize) {
    int length = strlen(input);
    int count = 1;
    int index = 0;

    for (int i = 1; i <= length; i++) {
        if (input[i] == input[i - 1]) {
            count++;
        } else {
            output[index].character = input[i - 1];
            output[index].frequency = count;
            index++;
            count = 1;
        }
    }
    
    *outputSize = index; // set the size of compressed data
}

// Function to decompress the compressed data back into the original string
void decompressString(const CompressedData *input, int inputSize, char *output, int *outputLength) {
    int index = 0;

    for (int i = 0; i < inputSize; i++) {
        for (int j = 0; j < input[i].frequency; j++) {
            output[index++] = input[i].character;
        }
    }
    
    output[index] = '\0'; // null-terminate the decompressed string
    *outputLength = index; // set the length of the decompressed data
}

// Function to print compressed data
void printCompressedData(const CompressedData *data, int size) {
    for (int i = 0; i < size; i++) {
        printf("Character: '%c', Frequency: %d\n", data[i].character, data[i].frequency);
    }
}

int main() {
    char input[MAX_STRING_LENGTH];
    printf("Enter a string to compress: ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    CompressedData compressed[MAX_STRING_LENGTH];
    int compressedSize = 0;

    // Compress the input string
    compressString(input, compressed, &compressedSize);

    // Print compressed data
    printf("\nCompressed Data:\n");
    printCompressedData(compressed, compressedSize);

    // Now let's decompress it back
    char decompressed[MAX_STRING_LENGTH];
    int decompressedLength = 0;

    // Decompress the compressed string
    decompressString(compressed, compressedSize, decompressed, &decompressedLength);

    // Print the decompressed result
    printf("\nDecompressed string:\n");
    printf("%s\n", decompressed);

    return 0;
}