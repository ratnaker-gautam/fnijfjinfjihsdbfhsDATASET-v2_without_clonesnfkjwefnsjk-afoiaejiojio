//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform run-length encoding
char* run_length_encode(const char* str) {
    int len = strlen(str);
    if (len == 0) return strdup("");

    // To hold the compressed result
    char* compressed = (char*)malloc(len * 2 + 1); // Worst case: no compression
    if (!compressed) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    int count = 1;
    int index = 0;

    for (int i = 1; i <= len; i++) {
        if (str[i] == str[i - 1]) {
            count++;
        } else {
            index += sprintf(compressed + index, "%c%d", str[i - 1], count);
            count = 1; // Reset count for new character
        }
    }

    compressed[index] = '\0'; // Null-terminate the string

    return compressed;
}

// Function to perform run-length decoding
char* run_length_decode(const char* str) {
    int len = strlen(str);
    char* decoded = (char*)malloc(len * 2 + 1); // Worst case: all single characters
    if (!decoded) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    int index = 0;

    for (int i = 0; i < len; i++) {
        char current_char = str[i];
        i++; // Advance to the number

        // Read the number
        int count = 0;
        while (i < len && str[i] >= '0' && str[i] <= '9') {
            count = count * 10 + (str[i] - '0'); // Create the count from digits
            i++;
        }
        i--; // Offset for the loop increment

        // Fill the decoded string with the current character
        for (int j = 0; j < count; j++) {
            decoded[index++] = current_char;
        }
    }
    decoded[index] = '\0'; // Null-terminate the string

    return decoded;
}

int main() {
    const char* original = "aaabbbccdde";
    
    // Run-length encoding
    char* compressed = run_length_encode(original);
    printf("Original: %s\n", original);
    printf("Compressed: %s\n", compressed);

    // Run-length decoding
    char* decompressed = run_length_decode(compressed);
    printf("Decompressed: %s\n", decompressed);

    // Free allocated memory
    free(compressed);
    free(decompressed);

    return 0;
}