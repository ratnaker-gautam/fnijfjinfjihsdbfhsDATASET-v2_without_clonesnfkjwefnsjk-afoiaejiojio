//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

// Define the maximum length of a compressed string
#define MAX_COMPRESSED_LENGTH 1024

// Function to compress a string using the LZW algorithm
int compress(char *uncompressed, char *compressed) {
    // Create a dictionary to store the compressed codes
    char dictionary[4096];

    // Initialize the dictionary
    for (int i = 0; i < 256; i++) {
        dictionary[i] = i;
    }

    // Initialize the compressed string
    int compressed_length = 0;

    // Initialize the current code
    int code = 256;

    // Iterate over the uncompressed string
    for (int i = 0; i < strlen(uncompressed); i++) {
        // Get the current character
        char c = uncompressed[i];

        // Get the current string
        char s[2] = {c, '\0'};

        // Check if the current string is in the dictionary
        int index = -1;
        for (int j = 0; j < code; j++) {
            if (strcmp(dictionary[j], s) == 0) {
                index = j;
                break;
            }
        }

        // If the current string is in the dictionary, add the code to the compressed string
        if (index != -1) {
            compressed[compressed_length++] = index;
        }

        // If the current string is not in the dictionary, add the current character to the dictionary
        else {
            dictionary[code++] = s;
            compressed[compressed_length++] = index;
        }
    }

    // Return the compressed string length
    return compressed_length;
}

// Function to decompress a string using the LZW algorithm
int decompress(char *compressed, char *decompressed) {
    // Create a dictionary to store the decompressed codes
    char dictionary[4096];

    // Initialize the dictionary
    for (int i = 0; i < 256; i++) {
        dictionary[i] = i;
    }

    // Initialize the decompressed string
    int decompressed_length = 0;

    // Initialize the current code
    int code = 256;

    // Iterate over the compressed string
    for (int i = 0; i < strlen(compressed); i++) {
        // Get the current code
        int index = compressed[i];

        // Get the current string
        char s[2] = {dictionary[index], '\0'};

        // Add the current string to the decompressed string
        decompressed[decompressed_length++] = dictionary[index];

        // Add the current character to the dictionary
        dictionary[code++] = s;
    }

    // Return the decompressed string length
    return decompressed_length;
}

// Main function
int main() {
    // Get the uncompressed string
    char uncompressed[] = "TOBEORNOTTOBEORTOBEORNOT";

    // Compress the string
    char compressed[MAX_COMPRESSED_LENGTH];
    int compressed_length = compress(uncompressed, compressed);

    // Print the compressed string
    printf("Compressed string: %s\n", compressed);

    // Decompress the string
    char decompressed[MAX_COMPRESSED_LENGTH];
    int decompressed_length = decompress(compressed, decompressed);

    // Print the decompressed string
    printf("Decompressed string: %s\n", decompressed);

    return 0;
}