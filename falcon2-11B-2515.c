//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress a string using run-length encoding
void compressString(char* str, int* compressedLength) {
    int count = 0, length = 0;
    char* compressed = (char*)malloc((strlen(str) + 1) * sizeof(char));
    
    // Count consecutive occurrences of each character
    for (int i = 0; i < strlen(str); i++) {
        if (str[i]!= str[i+1]) {
            count = 1;
            length++;
        } else {
            count++;
        }
        
        // Append character and count to compressed string
        compressed[length] = str[i];
        compressed[length+1] = count;
        length += 2;
    }
    
    // Append end-of-string character
    compressed[length] = '\0';
    
    // Set compressedLength to length of compressed string
    *compressedLength = length;
}

// Function to decompress a string using run-length encoding
void decompressString(char* compressed, int compressedLength, char* decompressed) {
    int count, i = 0;
    
    // Loop through compressed string
    for (int j = 0; j < compressedLength; j++) {
        count = compressed[j] - '0';
        
        // Decrement count and append character to decompressed string
        for (int k = 0; k < count; k++) {
            decompressed[i++] = compressed[j+1];
        }
    }
    
    // Append end-of-string character to decompressed string
    decompressed[i] = '\0';
}

int main() {
    // Input string
    char str[] = "aaaaabbbbccccdddd";
    int strLength = strlen(str);
    
    // Allocate memory for compressed string
    int compressedLength;
    char* compressed = (char*)malloc((strLength + 1) * sizeof(char));
    
    // Compress string
    compressString(str, &compressedLength);
    
    // Print compressed string
    printf("Compressed string: %s\n", compressed);
    
    // Allocate memory for decompressed string
    char decompressed[strLength+1];
    
    // Decompress string
    decompressString(compressed, compressedLength, decompressed);
    
    // Print decompressed string
    printf("Decompressed string: %s\n", decompressed);
    
    // Free memory
    free(compressed);
    
    return 0;
}