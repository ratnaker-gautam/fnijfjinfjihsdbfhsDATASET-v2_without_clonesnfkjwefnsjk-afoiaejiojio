//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A function to compress a string using run-length encoding
char* compress(const char* input) {
    int length = strlen(input);
    // Max possible compressed length can't be more than twice the input length
    char* compressed = (char*)malloc(2 * length + 1);
    if (!compressed) {
        printf("Oh Death, where art thou? Memory could not be allocated!\n");
        return NULL;
    }
    
    int count = 1;
    int index = 0;

    for (int i = 0; i < length; i++) {
        // If the next character is the same as the current
        if (i + 1 < length && input[i] == input[i + 1]) {
            count++;
        } else {
            index += sprintf(compressed + index, "%c%d", input[i], count);
            count = 1;
        }
    }

    compressed[index] = '\0';

    // In the case it expands more than the original
    if (strlen(compressed) >= length) {
        free(compressed);
        return strdup(input); // Return the original string
    }
    return compressed;
}

// A function to decompress a string encoded with run-length encoding
char* decompress(const char* input) {
    int length = strlen(input);
    char* decompressed = (char*)malloc(length * 10 + 1); // Allocate more for safety
    if (!decompressed) {
        printf("Alas! Memory could not be allocated for your love!\n");
        return NULL;
    }

    int index = 0;
    for (int i = 0; i < length; i++) {
        char current = input[i];
        
        // Get the number that follows it
        if (i + 1 < length && isdigit(input[i + 1])) {
            int count = input[++i] - '0'; // Convert char digit to int
            while (isdigit(input[i + 1])) { // For numbers greater than 9
                count = count * 10 + (input[++i] - '0');
            }
            for (int j = 0; j < count; j++) {
                decompressed[index++] = current;
            }
        }
    }

    decompressed[index] = '\0';
    return decompressed;
}

// The tragic testing scene, where love is compressed and then revealed
void test_compression() {
    const char* love_message = "Oh, Romeo! My heart is yours... forever!";
    printf("The original message: %s\n", love_message);

    char* compressed = compress(love_message);
    printf("The compressed message: %s\n", compressed);

    char* decompressed = decompress(compressed);
    printf("The decompressed message: %s\n", decompressed);

    free(compressed);
    free(decompressed);
}

int main() {
    test_compression();
    return 0;
}