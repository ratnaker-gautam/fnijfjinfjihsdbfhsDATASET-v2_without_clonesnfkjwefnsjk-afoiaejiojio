//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function declarations
char* compress(const char* input);
char* decompress(const char* input);
void handleError(const char* message);

// Main function
int main() {
    const char* original = "aaabbbccdde";
    printf("Original: %s\n", original);
    
    char* compressed = compress(original);
    printf("Compressed: %s\n", compressed);
    
    char* decompressed = decompress(compressed);
    printf("Decompressed: %s\n", decompressed);
    
    // Free allocated memory
    free(compressed);
    free(decompressed);
    
    return 0;
}

// Function to compress a string using Run-Length Encoding
char* compress(const char* input) {
    int length = strlen(input);
    if (length == 0) return strdup("");

    char* result = malloc(length * 2 + 1); // Maximum possible size for the result
    if (!result) handleError("Memory allocation failed");
    
    int count = 1;
    int index = 0;
    
    for (int i = 1; i <= length; i++) {
        if (input[i] == input[i - 1]) {
            count++;
        } else {
            index += sprintf(result + index, "%c%d", input[i - 1], count);
            count = 1;
        }
    }
    result[index] = '\0';
    return result;
}

// Function to decompress a string encoded with Run-Length Encoding
char* decompress(const char* input) {
    int length = strlen(input);
    if (length == 0) return strdup("");

    char* result = malloc(length * 10 + 1); // Maximum possible size for decompressed result
    if (!result) handleError("Memory allocation failed");

    int index = 0;
    for (int i = 0; i < length; i++) {
        char ch = input[i];
        i++;
        int count = 0;
        while (i < length && input[i] >= '0' && input[i] <= '9') {
            count = count * 10 + (input[i] - '0');
            i++;
        }
        i--; // Step back to process the character again
        for (int j = 0; j < count; j++) {
            result[index++] = ch;
        }
    }
    result[index] = '\0';
    return result;
}

// Simple error handling function
void handleError(const char* message) {
    fprintf(stderr, "%s\n", message);
    exit(EXIT_FAILURE);
}