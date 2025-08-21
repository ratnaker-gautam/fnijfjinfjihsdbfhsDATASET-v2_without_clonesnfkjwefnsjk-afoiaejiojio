//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress a string using Run-Length Encoding (RLE)
char* compress(char* str) {
    int n = strlen(str);
    char* compressed = malloc(n + 1); // +1 for null terminator
    
    int i, j, count = 1;
    compressed[0] = str[0];
    for (i = 1, j = 1; i < n; i++) {
        if (str[i] == str[i - 1]) {
            count++;
        } else {
            sprintf(&compressed[j++], "%d%c", count, str[i]);
            count = 1;
        }
    }
    
    sprintf(&compressed[j++], "%d%c", count, '\0'); // Append null terminator
    return compressed;
}

// Function to decompress a string compressed using RLE
char* decompress(char* str) {
    int n = strlen(str);
    char* decompressed = malloc(n * 2 + 1); // *2 for worst case (all characters are unique)
    
    int i, j = 0;
    for (i = 0; i < n; i++) {
        if (isdigit(str[i])) { // If current character is a digit
            int count = atoi(&str[i]); // Convert it to an integer
            while (count--) {
                decompressed[j++] = str[i + 1]; // Append the next character count times
            }
            i++; // Skip the next character (the character to be repeated)
        } else {
            decompressed[j++] = str[i]; // If not a digit, just append it
        }
    }
    
    decompressed[j++] = '\0'; // Append null terminator
    return decompressed;
}

int main() {
    char* str = "AAABBBCCCDDDEEE";
    
    printf("Original string: %s\n", str);
    
    char* compressed = compress(str);
    printf("Compressed string: %s\n", compressed);
    
    char* decompressed = decompress(compressed);
    printf("Decompressed string: %s\n", decompressed);
    
    free(compressed);
    free(decompressed);
    
    return 0;
}