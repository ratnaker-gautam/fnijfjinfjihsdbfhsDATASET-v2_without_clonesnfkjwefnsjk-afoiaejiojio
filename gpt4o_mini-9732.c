//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform Run-Length Encoding (RLE)
char* runLengthEncode(const char* input) {
    int length = strlen(input);
    char* encoded = malloc(2 * length + 1); // Max size of encoded string
    if (encoded == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    
    int count = 1;       // Count of occurrences
    int index = 0;      // Index for the encoded string
    for (int i = 1; i <= length; i++) {
        // If the current character matches the next one, increase count
        if (input[i] == input[i - 1]) {
            count++;
        } else {
            // If a different character is found, store the previous character and its count
            index += sprintf(&encoded[index], "%c%d", input[i - 1], count);
            count = 1; // Reset count for new character
        }
    }
    
    encoded[index] = '\0'; // Null-terminate the string
    return encoded;         // Return the encoded string
}

// Function to perform Run-Length Decoding
char* runLengthDecode(const char* encoded) {
    char* decoded = malloc(2 * strlen(encoded)); // Max size for the decoded string
    if (decoded == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    
    int index = 0; // Index for the decoded string
    for (int i = 0; encoded[i] != '\0'; i++) {
        char ch = encoded[i]; // Current character
        i++; // Move to the count character

        // Extract the count (which can be more than one digit)
        int count = 0;
        while (encoded[i] >= '0' && encoded[i] <= '9') {
            count = count * 10 + (encoded[i] - '0');
            i++;
        }
        i--; // Adjust back because of the last increment

        // Append the character 'count' times
        for (int j = 0; j < count; ++j) {
            decoded[index++] = ch;
        }
    }

    decoded[index] = '\0'; // Null-terminate the string
    return decoded;        // Return the decoded string
}

// Main function to demonstrate compression and decompression
int main() {
    // Sample string to be compressed
    const char* original = "aaaabbbccdaaeeff"; 
    printf("Original String: %s\n", original);
    
    // Performing RLE compression
    char* compressed = runLengthEncode(original);
    printf("Compressed String: %s\n", compressed);
    
    // Performing RLE decompression
    char* decompressed = runLengthDecode(compressed);
    printf("Decompressed String: %s\n", decompressed);
    
    // Clean up allocated memory
    free(compressed);
    free(decompressed);

    return 0; // Indicate successful execution
}