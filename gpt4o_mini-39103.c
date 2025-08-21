//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024

typedef struct {
    char character;
    int count;
} CharCount;

void compress(char *inputStr, char *outputStr) {
    CharCount counts[MAX_LENGTH];
    int index = 0, outputIndex = 0;
    
    for (int i = 0; i < strlen(inputStr); i++) {
        if (i == 0 || inputStr[i] != inputStr[i - 1]) {
            if (i > 0) {
                counts[index++] = (CharCount){inputStr[i - 1], i - (outputIndex > 0 ? outputIndex : 1)};
            }
            outputIndex = i;
        }
    }
    counts[index++] = (CharCount){inputStr[strlen(inputStr) - 1], strlen(inputStr) - outputIndex};

    for (int j = 0; j < index; j++) {
        outputStr[j * 2] = counts[j].character;
        outputStr[j * 2 + 1] = counts[j].count + '0'; // Convert int to char
    }
    outputStr[index * 2] = '\0'; // Null-terminate the output string
}

void decompress(char *inputStr, char *outputStr) {
    int length = strlen(inputStr);
    int outputIndex = 0;

    for (int i = 0; i < length; i += 2) {
        char character = inputStr[i];
        int count = inputStr[i + 1] - '0'; // Convert char to int
        for (int j = 0; j < count; j++) {
            outputStr[outputIndex++] = character;
        }
    }
    outputStr[outputIndex] = '\0'; // Null-terminate the output string
}

int main() {
    char inputStr[MAX_LENGTH];
    char compressedStr[MAX_LENGTH];
    char decompressedStr[MAX_LENGTH];

    printf("Enter a string to compress: ");
    fgets(inputStr, MAX_LENGTH, stdin);
    
    // Remove newline character if present
    size_t len = strlen(inputStr);
    if (len > 0 && inputStr[len - 1] == '\n') {
        inputStr[len - 1] = '\0';
    }

    compress(inputStr, compressedStr);
    printf("Compressed string: %s\n", compressedStr);

    decompress(compressedStr, decompressedStr);
    printf("Decompressed string: %s\n", decompressedStr);

    return 0;
}