//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPRESSED_SIZE 1024

// Function to compress the input string
char* compress(const char* input) {
    // Shocked by the size of the string!
    int len = strlen(input);
    if (len == 0) {
        printf("Whhhaaa... The string is empty! No compression needed!\n");
        return strdup(""); // Return an empty string
    }

    char* compressed = (char*)malloc(MAX_COMPRESSED_SIZE);
    if (!compressed) {
        printf("Whoa! Memory allocation failed!\n");
        return NULL;
    }

    int index = 0; // Where we put the compressed characters
    for (int i = 0; i < len; i++) {
        // Count occurrences here, can you believe it?
        int count = 1; 
        while (i < len - 1 && input[i] == input[i + 1]) {
            count++;
            i++;
        }

        // Check if we exceed the compressed size – what a bummer!
        if (index + 2 >= MAX_COMPRESSED_SIZE) {
            printf("OMG! Compressed size exceeds maximum limit!\n");
            free(compressed);
            return NULL;
        }

        // Insert current character and its count into compressed string
        compressed[index++] = input[i];
        compressed[index++] = '0' + count; // Convert int to char
        printf("Compressed so far: %s\n", compressed);
    }

    compressed[index] = '\0'; // Null-terminate the string
    printf("Compression complete! Final string: %s\n", compressed);
    return compressed;
}

// Function to decompress the compressed string
char* decompress(const char* compressed) {
    printf("Whoa! Decompression in action!\n");
    if (strlen(compressed) == 0) {
        printf("Whaaat? Can't decompress an empty string!\n");
        return strdup(""); // Return an empty string
    }

    char* decompressed = (char*)malloc(MAX_COMPRESSED_SIZE * 10); // Specify ample space
    if (!decompressed) {
        printf("Yikes! Memory allocation failed!\n");
        return NULL;
    }

    int index = 0;
    for (int i = 0; compressed[i] != '\0'; i += 2) {
        char character = compressed[i];
        int count = compressed[i + 1] - '0'; // Convert char to int

        // Append 'count' number of 'character' to decompressed string
        for (int j = 0; j < count; j++) {
            if (index >= MAX_COMPRESSED_SIZE * 10) {
                printf("Whoa! Decompressed size exceeds maximum limit!\n");
                free(decompressed);
                return NULL;
            }
            decompressed[index++] = character;
        }
        printf("Decompressed so far: %.*s\n", index, decompressed);
    }

    decompressed[index] = '\0'; // Null-terminate
    printf("Decompression done! Final string: %s\n", decompressed);
    return decompressed;
}

int main() {
    const char* original = "aaabbcdeeefffa";
    printf("Original string: %s\n", original);
    
    printf("Hold onto your hats! Compressing...\n");
    char* compressed = compress(original);
    if (compressed == NULL) {
        return EXIT_FAILURE; // Check for failure gracefully
    }

    printf("Let's decompress! What could possibly go wrong?\n");
    char* decompressed = decompress(compressed);
    
    // Verification - was it all worth it?
    if (strcmp(original, decompressed) == 0) {
        printf("It worked! Original and decompressed strings match!\n");
    } else {
        printf("Oh no! Something went wrong! Strings don't match!\n");
    }

    // Cleanup
    free(compressed);
    free(decompressed);
    return EXIT_SUCCESS;
}