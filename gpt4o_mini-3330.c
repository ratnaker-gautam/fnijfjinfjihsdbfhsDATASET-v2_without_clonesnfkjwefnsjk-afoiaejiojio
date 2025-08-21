//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DICT_SIZE 4096
#define MAX_OUTPUT_SIZE 1024

typedef struct {
    unsigned char *data;
    size_t size;
} DictionaryEntry;

// A simple dictionary to store the data
DictionaryEntry dictionary[MAX_DICT_SIZE];
size_t dictSize = 0;

// Function to add a new entry in the dictionary
void addToDictionary(const unsigned char *entry, size_t len) {
    if (dictSize < MAX_DICT_SIZE) {
        dictionary[dictSize].data = (unsigned char *)malloc(len);
        memcpy(dictionary[dictSize].data, entry, len);
        dictionary[dictSize].size = len;
        dictSize++;
    } else {
        fprintf(stderr, "Dictionary size exceeded\n");
    }
}

// Function to find the longest substring in the dictionary
size_t findLongestMatch(const unsigned char *input, size_t len) {
    size_t maxLen = 0;
    size_t index = 0;

    for (size_t i = 0; i < dictSize; i++) {
        size_t matchLen = 0;

        while (matchLen < dictionary[i].size && matchLen < len 
               && input[matchLen] == dictionary[i].data[matchLen]) {
            matchLen++;
        }

        if (matchLen > maxLen) {
            maxLen = matchLen;
            index = i;
        }
    }

    return maxLen > 0 ? index : (size_t)-1;
}

// Simple compression function using a basic LZ77 algorithm
void compress(const char *input) {
    size_t len = strlen(input);
    size_t outputSize = 0;
    unsigned char output[MAX_OUTPUT_SIZE];

    for (size_t i = 0; i < len; ) {
        size_t matchIndex = findLongestMatch((unsigned char *)(input + i), len - i);
        
        if (matchIndex != (size_t)-1) {
            size_t matchLength = dictionary[matchIndex].size;
            // Writing the index of the match and its length
            if (outputSize + 2 <= MAX_OUTPUT_SIZE) {
                output[outputSize++] = matchIndex;
                output[outputSize++] = (unsigned char) matchLength;
            }
            i += matchLength; // move past the matched string
        } else {
            // No match found; output the current character byte
            if (outputSize + 1 <= MAX_OUTPUT_SIZE) {
                output[outputSize++] = (unsigned char) input[i];
            }
            addToDictionary((unsigned char *)(input + i), 1);
            i++; // move to the next character
        }
    }

    // Print the compressed output
    printf("Compressed output: ");
    for (size_t j = 0; j < outputSize; j++) {
        printf("%d ", output[j]);
    }
    printf("\n");
}

// Function to free up the allocated dictionary entries
void freeDictionary() {
    for (size_t i = 0; i < dictSize; i++) {
        free(dictionary[i].data);
    }
}

int main() {
    const char *input = "abracadabra";
  
    // Adding initial characters to the dictionary
    for (size_t i = 0; i < strlen(input); i++) {
        addToDictionary((unsigned char *)&input[i], 1);
    }

    compress(input);
    freeDictionary();

    return 0;
}