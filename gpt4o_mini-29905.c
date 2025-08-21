//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_SIZE 1024
#define MAX_COMPRESSED_SIZE 512
#define CHAR_MAP_SIZE 256

void initializeCharCount(int charCount[]) {
    for (int i = 0; i < CHAR_MAP_SIZE; i++) {
        charCount[i] = 0;
    }
}

void countCharacters(const char *input, int charCount[]) {
    while (*input) {
        charCount[(unsigned char)*input]++;
        input++;
    }
}

void generateHuffmanCodes(int charCount[], char codes[CHAR_MAP_SIZE][MAX_STRING_SIZE], char code[], int depth) {
    int leftIndex = -1, rightIndex = -1;
    int min1 = 0, min2 = 0;

    for (int i = 0; i < CHAR_MAP_SIZE; i++) {
        if (charCount[i] > 0) {
            if (leftIndex == -1 || charCount[i] < min1) {
                rightIndex = leftIndex;
                min2 = min1;
                leftIndex = i;
                min1 = charCount[i];
            } else if (rightIndex == -1 || charCount[i] < min2) {
                rightIndex = i;
                min2 = charCount[i];
            }
        }
    }

    if (leftIndex != -1) {
        code[depth] = '0';
        code[depth + 1] = '\0';
        strcpy(codes[leftIndex], code);
        generateHuffmanCodes(charCount, codes, code, depth + 1);
    }

    if (rightIndex != -1) {
        code[depth] = '1';
        code[depth + 1] = '\0';
        strcpy(codes[rightIndex], code);
        generateHuffmanCodes(charCount, codes, code, depth + 1);
    }
}

void compress(const char *input, char *output) {
    int charCount[CHAR_MAP_SIZE];
    initializeCharCount(charCount);
    
    countCharacters(input, charCount);

    char codes[CHAR_MAP_SIZE][MAX_STRING_SIZE] = {0};
    char code[MAX_STRING_SIZE] = {0};
    
    generateHuffmanCodes(charCount, codes, code, 0);
    
    output[0] = '\0';

    while (*input) {
        strcat(output, codes[(unsigned char)*input]);
        input++;
    }
}

int main() {
    char input[MAX_STRING_SIZE];
    char compressed[MAX_COMPRESSED_SIZE * 8] = {0};  // Hypothetical maximum output size

    printf("Enter a string to compress:\n");
    fgets(input, MAX_STRING_SIZE, stdin);

    // Remove trailing newline
    input[strcspn(input, "\n")] = '\0';

    compress(input, compressed);
    
    printf("Original string: %s\n", input);
    printf("Compressed string (in bits): %s\n", compressed);

    return 0;
}