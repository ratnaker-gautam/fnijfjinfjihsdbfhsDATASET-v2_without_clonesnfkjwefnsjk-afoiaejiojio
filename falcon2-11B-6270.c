//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to compress a string using LZW algorithm
char* compressString(char* str, int* length) {
    // Initialise LZW table
    int lzwTable[256];
    memset(lzwTable, -1, sizeof(lzwTable));

    // Loop over all characters in string
    for (int i = 0; i < strlen(str); i++) {
        // Check if character has been seen before
        int index = *length - 1;
        while (lzwTable[index]!= -1 && str[index]!= str[i]) {
            index = lzwTable[index];
        }

        // If character has been seen before, increment its index
        if (lzwTable[index]!= -1) {
            lzwTable[index] = (lzwTable[index] + 1) % 256;
        }
        // If character has not been seen before, create a new entry in LZW table
        else {
            lzwTable[index] = i;
            *length += 1;
        }
    }

    // Generate compressed string
    char* compressedString = (char*)malloc(sizeof(char) * (*length + 1));
    memset(compressedString, 0, sizeof(char) * (*length + 1));
    int index = 0;
    for (int i = 0; i < strlen(str); i++) {
        int j = lzwTable[i];
        while (j!= -1) {
            compressedString[index] = str[j];
            index += 1;
            j = lzwTable[j];
        }
    }
    compressedString[index] = '\0';
    return compressedString;
}

int main() {
    // Test data
    char* inputString = "abcabcbb";
    int length;

    // Compress input string using LZW algorithm
    char* compressedString = compressString(inputString, &length);

    // Print compressed string
    printf("Compressed string: %s\n", compressedString);

    // Free memory
    free(compressedString);

    return 0;
}