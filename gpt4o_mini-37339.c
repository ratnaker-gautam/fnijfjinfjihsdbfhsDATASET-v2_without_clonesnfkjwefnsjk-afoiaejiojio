//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform run-length encoding
char* runLengthEncode(const char* str) {
    int n = strlen(str);
    if (n == 0) return "";

    // Allocate an array that can hold the encoded string
    char* encoded = malloc(2 * n + 1); // In worst case, all characters are different
    int idx = 0;

    for (int i = 0; i < n; i++) {
        // Count occurrences of str[i]
        int count = 1;
        while (i + 1 < n && str[i] == str[i + 1]) {
            count++;
            i++;
        }

        // Store the character and its count
        idx += sprintf(encoded + idx, "%c%d", str[i], count);
    }
    
    return encoded;
}

// Function to perform run-length decoding
char* runLengthDecode(const char* encoded) {
    int n = strlen(encoded);
    char* decoded = malloc(2 * n + 1); // Allocate more than needed
    int idx = 0;

    for (int i = 0; i < n; i++) {
        char ch = encoded[i++];
        int count = 0;

        // Extract the count which might be more than one digit
        while (i < n && encoded[i] >= '0' && encoded[i] <= '9') {
            count = count * 10 + (encoded[i] - '0');
            i++;
        }
        i--; // step back since the loop will increment again
        
        // Add 'ch' count times to the decoded string
        for (int j = 0; j < count; j++) {
            decoded[idx++] = ch;
        }
    }
    
    decoded[idx] = '\0'; // Null-terminate the decoded string
    return decoded;
}

int main() {
    const char* inputStr = "aaabbbccdaa";
    printf("Original string: %s\n", inputStr);

    // Encode the string
    char* compressed = runLengthEncode(inputStr);
    printf("Compressed string: %s\n", compressed);

    // Decode the string
    char* decompressed = runLengthDecode(compressed);
    printf("Decompressed string: %s\n", decompressed);

    // Clean up memory
    free(compressed);
    free(decompressed);

    return 0;
}