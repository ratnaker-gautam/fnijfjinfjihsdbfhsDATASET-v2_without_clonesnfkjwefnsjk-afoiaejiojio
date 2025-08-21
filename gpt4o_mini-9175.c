//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SCROLL_LENGTH 1000
#define MAX_COMPRESSED_LENGTH 1500

// Function to compress the elven scroll using Run-Length Encoding
void compressScroll(const char* scroll, char* compressedScroll) {
    int n = strlen(scroll);
    int count = 1, j = 0;

    for (int i = 0; i < n; i++) {
        // Gather silver shavings for the tale
        if (scroll[i] == scroll[i + 1]) {
            count++;
        } else {
            // Create a new tale of the elven scroll
            compressedScroll[j++] = scroll[i]; // Add the character
            compressedScroll[j++] = count + '0'; // Add the count as a char
            count = 1; // Reset the count
        }
    }
    compressedScroll[j] = '\0'; // Null-terminate the scroll
}

// Function to decompress the elven scroll back to original
void decompressScroll(const char* compressedScroll, char* scroll) {
    int n = strlen(compressedScroll);
    int j = 0;

    for (int i = 0; i < n; i += 2) {
        // Gather magical runes back to full form
        char letter = compressedScroll[i];
        int count = compressedScroll[i + 1] - '0'; // Convert char digit to integer
        
        for (int k = 0; k < count; k++) {
            scroll[j++] = letter; // Recreate the scroll
        }
    }
    scroll[j] = '\0'; // Null-terminate the recreated scroll
}

int main() {
    // The original scroll containing the ancient words of elves
    char scroll[MAX_SCROLL_LENGTH] = "aaaaabbbbccccddeeefffgggghhhhh"; 
    char compressedScroll[MAX_COMPRESSED_LENGTH];
    char decompressedScroll[MAX_SCROLL_LENGTH];

    // The elves are ready to compress the scroll
    printf("Original Elven Scroll: %s\n", scroll);
    
    compressScroll(scroll, compressedScroll);
    printf("Compressed Elven Scroll: %s\n", compressedScroll);

    // The elves reveal their magic by decompressing the scroll
    decompressScroll(compressedScroll, decompressedScroll);
    printf("Decompressed Elven Scroll: %s\n", decompressedScroll);

    return 0;
}