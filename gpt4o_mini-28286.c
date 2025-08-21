//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256

// Structure to hold the compressed data
typedef struct {
    char character;
    int count;
} CharCount;

// Function to perform Run Length Encoding
int runLengthEncode(const char *input, CharCount *output) {
    int index = 0;
    int len = strlen(input);
    
    for (int i = 0; i < len; i++) {
        // Count the occurrences of each character
        int count = 1;
        while (i + 1 < len && input[i] == input[i + 1]) {
            count++;
            i++;
        }
        
        // Store the character and its count
        output[index].character = input[i];
        output[index].count = count;
        index++;
    }
    
    return index; // Return the number of unique characters
}

// Function to display the compressed data
void displayCompressed(CharCount *output, int size) {
    printf("Compressed Format:\n");
    for (int i = 0; i < size; i++) {
        printf("%c%d ", output[i].character, output[i].count);
    }
    printf("\n");
}

// Function to perform decompression
void runLengthDecode(CharCount *input, int size, char *output) {
    int index = 0;
    
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < input[i].count; j++) {
            output[index++] = input[i].character;
        }
    }
    output[index] = '\0'; // Null-terminate the string
}

// Main function to demonstrate the compression and decompression
int main() {
    char str[MAX_CHARS];
    CharCount compressed[MAX_CHARS];
    char decompressed[MAX_CHARS];

    printf("Enter a string to compress it (press Ctrl+D to end input):\n");
    
    // Read input string from user
    if (fgets(str, sizeof(str), stdin) == NULL) {
        printf("Error reading input.\n");
        return 1;
    }
    
    // Remove newline character from fgets
    str[strcspn(str, "\n")] = 0; 

    // Compression
    int compressedSize = runLengthEncode(str, compressed);
    displayCompressed(compressed, compressedSize);

    // Decompression
    runLengthDecode(compressed, compressedSize, decompressed);
    printf("Decompressed string:\n%s\n", decompressed);

    return 0;
}