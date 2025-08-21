//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256
#define BUFFER_SIZE 1024

typedef struct {
    char character;
    int frequency;
} CharFreq;

void calculateFrequencies(const char *input, CharFreq *charFreqArray, int *size) {
    int count[MAX_CHARS] = {0};
    for (int i = 0; input[i] != '\0'; i++) {
        count[(unsigned char)input[i]]++;
    }

    for (int i = 0; i < MAX_CHARS; i++) {
        if (count[i] > 0) {
            charFreqArray[*size].character = (char)i;
            charFreqArray[*size].frequency = count[i];
            (*size)++;
        }
    }
}

int compareFreq(const void *a, const void *b) {
    CharFreq *charA = (CharFreq *)a;
    CharFreq *charB = (CharFreq *)b;
    return charB->frequency - charA->frequency; // Descending order
}

void buildHuffmanTree(CharFreq *charFreqArray, int size) {
    // Using a simple greedy algorithm to create a visual Huffman Tree representation.
    printf("\nHuffman Tree Representation:\n"); // In a real application, this part would be more complex.
    for (int i = 0; i < size; i++) {
        printf("Character: '%c', Frequency: %d\n", charFreqArray[i].character, charFreqArray[i].frequency);
    }
}

void compress(const char *input) {
    CharFreq charFreqArray[MAX_CHARS];
    int size = 0;

    calculateFrequencies(input, charFreqArray, &size);
    qsort(charFreqArray, size, sizeof(CharFreq), compareFreq); // sort the frequencies

    buildHuffmanTree(charFreqArray, size);
    printf("\nCompressed data (not really compressed, just frequencies):\n");
    for (int i = 0; i < size; i++) {
        printf("%c: %d ", charFreqArray[i].character, charFreqArray[i].frequency);
    }
    printf("\n");
}

void readInput(char *buffer, size_t size) {
    printf("Enter text to compress (max %zu characters):\n", size - 1);
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline, if it exists
}

int main() {
    char input[BUFFER_SIZE];

    readInput(input, BUFFER_SIZE);
    compress(input);

    return 0;
}