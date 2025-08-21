//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define MAX_COMPRESSED_SIZE 2048
#define DICTIONARY_SIZE 256

typedef struct {
    unsigned char character;
    int frequency;
} CharFreq;

void calculateFrequencies(const unsigned char *input, CharFreq *freqArray, int *uniqueChars) {
    int count[DICTIONARY_SIZE] = {0};

    for (int i = 0; input[i]; i++) {
        count[input[i]]++;
    }

    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (count[i] > 0) {
            freqArray[*uniqueChars].character = (unsigned char) i;
            freqArray[*uniqueChars].frequency = count[i];
            (*uniqueChars)++;
        }
    }
}

int compare(const void *a, const void *b) {
    return ((CharFreq *)b)->frequency - ((CharFreq *)a)->frequency;
}

void compress(const unsigned char *input, unsigned char *compressedOutput, int *outputSize) {
    CharFreq freqArray[DICTIONARY_SIZE] = {{0}};
    int uniqueChars = 0;
    
    calculateFrequencies(input, freqArray, &uniqueChars);

    qsort(freqArray, uniqueChars, sizeof(CharFreq), compare);

    unsigned char *codebook[DICTIONARY_SIZE] = {NULL};

    for (int i = 0; i < uniqueChars; i++) {
        codebook[freqArray[i].character] = (unsigned char *)malloc(8);
        sprintf((char *)codebook[freqArray[i].character], "%d", i);
    }
    
    // Compression
    int compressedIndex = 0;

    for (int i = 0; input[i]; i++) {
        if (compressedIndex >= MAX_COMPRESSED_SIZE - 1) {
            fprintf(stderr, "Compressed data exceeds maximum size\n");
            exit(EXIT_FAILURE);
        }
        strcat((char *)compressedOutput, (char *)codebook[input[i]]);
        compressedIndex += strlen((char *)codebook[input[i]]);
    }

    compressedOutput[compressedIndex] = '\0';
    *outputSize = compressedIndex;

    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        free(codebook[i]);
    }
}

void decompress(const unsigned char *compressedInput, unsigned char *decompressedOutput) {
    const char *token;
    char *inputCopy = strdup((const char *)compressedInput);
    int index = 0;

    // Split compressed input
    token = strtok(inputCopy, " ");
    
    while (token != NULL) {
        int charIndex = atoi(token);
        if (charIndex < 0 || charIndex >= DICTIONARY_SIZE) {
            fprintf(stderr, "Invalid character index: %d\n", charIndex);
            free(inputCopy);
            exit(EXIT_FAILURE);
        }
        decompressedOutput[index++] = (unsigned char)charIndex;
        token = strtok(NULL, " ");
    }
    
    decompressedOutput[index] = '\0';
    free(inputCopy);
}

int main() {
    unsigned char input[MAX_INPUT_SIZE];
    unsigned char compressed[MAX_COMPRESSED_SIZE] = "";
    unsigned char decompressed[MAX_INPUT_SIZE];
    int compressedSize = 0;

    printf("Enter the string to compress: ");
    fgets((char *)input, sizeof(input), stdin);
    input[strcspn((char *)input, "\n")] = 0; // Remove newline character

    compress(input, compressed, &compressedSize);
    printf("Compressed output: %s\n", compressed);

    decompress(compressed, decompressed);
    printf("Decompressed output: %s\n", decompressed);

    return 0;
}