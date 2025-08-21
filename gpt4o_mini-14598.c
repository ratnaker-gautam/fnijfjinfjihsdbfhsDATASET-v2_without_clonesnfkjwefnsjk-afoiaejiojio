//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform Run-Length Encoding
char* run_length_encode(const char* input) {
    int length = strlen(input);
    if (length == 0) return "";

    char* encoded = malloc(length * 2 + 1); // Worst case scenario allocation
    if (!encoded) return NULL;

    int count = 1;
    int idx = 0;

    for (int i = 1; i <= length; i++) {
        if (input[i] == input[i - 1]) {
            count++;
        } else {
            idx += sprintf(encoded + idx, "%c%d", input[i - 1], count);
            count = 1;
        }
    }

    return encoded;
}

// Function to perform Run-Length Decoding
char* run_length_decode(const char* encoded) {
    int length = strlen(encoded);
    char* decoded = malloc(length * 2 + 1); // Worst case scenario allocation
    if (!decoded) return NULL;

    int idx = 0;
    
    for (int i = 0; i < length; i++) {
        char current_char = encoded[i];
        i++;
        int count = 0;
        while (i < length && isdigit(encoded[i])) {
            count = count * 10 + (encoded[i] - '0');
            i++;
        }
        for (int j = 0; j < count; j++) {
            decoded[idx++] = current_char;
        }
        i--; // adjust because of the extra increment in the while loop
    }
    decoded[idx] = '\0'; // Null-terminate the decoded string

    return decoded;
}

void free_memory(char* ptr) {
    free(ptr);
}

int main() {
    const char* original = "aaabbbccccddddddeee";
    printf("Original: %s\n", original);

    char* encoded = run_length_encode(original);
    printf("Encoded: %s\n", encoded);

    char* decoded = run_length_decode(encoded);
    printf("Decoded: %s\n", decoded);

    free_memory(encoded);
    free_memory(decoded);
    
    return 0;
}