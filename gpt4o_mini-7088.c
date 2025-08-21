//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define MAX_COMPRESSED_SIZE 512
#define DICTIONARY_SIZE 256

// A structure to hold dictionary entries
typedef struct {
    unsigned char key; // character
    unsigned int index; // index of its first occurrence
    unsigned int length; // length of the sequence
} DictEntry;

// A function to compress input data using a simple LZ77-based algorithm
unsigned char* compress(const unsigned char* input, size_t* compressedSize) {
    static DictEntry dictionary[DICTIONARY_SIZE];
    size_t inputLen = strlen((const char*)input);
    unsigned char* output = malloc(MAX_COMPRESSED_SIZE);
    size_t outputIndex = 0;
    
    // Initialize dictionary
    for (int i = 0; i < DICTIONARY_SIZE; ++i) {
        dictionary[i].key = 0;
        dictionary[i].index = 0;
        dictionary[i].length = 0;
    }

    size_t i = 0;
    while (i < inputLen) {
        unsigned int matchIndex = 0;
        unsigned int matchLength = 0;
        
        // Find the longest match in the dictionary
        for (int j = 0; j < DICTIONARY_SIZE; ++j) {
            if (dictionary[j].key == input[i] && dictionary[j].length > matchLength) {
                matchIndex = dictionary[j].index;
                matchLength = dictionary[j].length;
            }
        }

        // If there's a match, output the dictionary reference (index, length)
        if (matchLength > 0) {
            if (outputIndex + 2 < MAX_COMPRESSED_SIZE) {
                output[outputIndex++] = (unsigned char)matchIndex;   // Output the match index
                output[outputIndex++] = (unsigned char)matchLength;  // Output the match length
            }
            i += matchLength; // Skip the matched length
        } else { // No match, output the current character
            if (outputIndex < MAX_COMPRESSED_SIZE) {
                output[outputIndex++] = input[i++];
            }
        }

        // Update the dictionary with the new character
        if (outputIndex > 1) { 
            for (int j = 0; j < DICTIONARY_SIZE; ++j) {
                if (dictionary[j].key == 0) {
                    dictionary[j].key = input[i - 1]; // Store the last character
                    dictionary[j].index = i - 1; 
                    dictionary[j].length = 1; // Each character stored as a length of 1
                    break;
                }
            }
        }
    }
    
    *compressedSize = outputIndex;
    return output;
}

// Display the compressed output in hex format
void displayCompressed(const unsigned char* compressed, size_t size) {
    for (size_t i = 0; i < size; ++i) {
        printf("%02X ", compressed[i]);
    }
    printf("\n");
}

// Driver function to test compression
int main() {
    unsigned char input[MAX_INPUT_SIZE];
    
    printf("Enter a string to compress (max %d characters): ", MAX_INPUT_SIZE - 1);
    fgets((char*)input, MAX_INPUT_SIZE, stdin);
    input[strcspn((char*)input, "\n")] = 0; // Remove newline from input
    
    size_t compressedSize;
    unsigned char* compressedData = compress(input, &compressedSize);
    
    printf("Original input: %s\n", input);
    printf("Compressed data (hex): ");
    displayCompressed(compressedData, compressedSize);
    
    free(compressedData); // Free allocated memory
    return 0;
}