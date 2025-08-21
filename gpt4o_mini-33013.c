//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress a string using Run-Length Encoding (RLE)
char* rle_compress(const char* input) {
    int input_length = strlen(input);
    char* compressed = (char*)malloc(2 * input_length + 1); // Worst case scenario
    if (!compressed) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }

    int count = 1;
    int j = 0;

    for (int i = 0; i < input_length; i++) {
        if (input[i] == input[i + 1]) {
            count++;
        } else {
            // Store the character and its count
            j += sprintf(&compressed[j], "%c%d", input[i], count);
            count = 1; // Reset count
        }
    }
    compressed[j] = '\0'; // Null-terminate the string
    return compressed;
}

// Function to decompress a string which was compressed with RLE
char* rle_decompress(const char* input) {
    int length = strlen(input);
    char* decompressed = (char*)malloc(length * 2 + 1); // Allocate max size for decompressed string
    if (!decompressed) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }

    int j = 0;

    for (int i = 0; i < length; i++) {
        char current_char = input[i];
        i++;
        int count = 0;

        // Retrieve the count
        while (i < length && input[i] >= '0' && input[i] <= '9') {
            count = count * 10 + (input[i] - '0');
            i++;
        }
        i--; // Step back since we advance one extra

        for (int k = 0; k < count; k++) {
            decompressed[j++] = current_char; // Repeat the character 'count' times
        }
    }
    decompressed[j] = '\0'; // Null-terminate the string
    return decompressed;
}

int main() {
    const char* input_string = "aaabbbcccaaa";
    printf("Original String: %s\n", input_string);

    char* compressed_string = rle_compress(input_string);
    printf("Compressed String: %s\n", compressed_string);

    char* decompressed_string = rle_decompress(compressed_string);
    printf("Decompressed String: %s\n", decompressed_string);

    // Free allocated memory
    free(compressed_string);
    free(decompressed_string);

    return 0;
}