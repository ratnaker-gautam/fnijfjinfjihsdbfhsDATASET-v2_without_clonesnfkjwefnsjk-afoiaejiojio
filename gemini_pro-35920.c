//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom compression algorithm
char* compress(char* input) {
    // Count consecutive character occurrences
    int counts[256] = {0};
    int max_count = 0;
    char most_frequent_char = 0;
    for (int i = 0; input[i] != 0; i++) {
        counts[input[i]]++;
        if (counts[input[i]] > max_count) {
            max_count = counts[input[i]];
            most_frequent_char = input[i];
        }
    }

    // Build compressed string
    char* compressed = malloc(strlen(input) + 2);
    compressed[0] = most_frequent_char;
    compressed[1] = max_count;
    for (int i = 0; input[i] != 0; i++) {
        if (input[i] != most_frequent_char) {
            strcat(compressed, &input[i]);
        }
    }
    return compressed;
}

// Decompression function
char* decompress(char* compressed) {
    // Extract compression parameters
    char most_frequent_char = compressed[0];
    int max_count = compressed[1];

    // Reconstruct original string by repeating most frequent character
    char* decompressed = malloc(strlen(compressed) * max_count + 1);
    for (int i = 0; i < max_count; i++) {
        decompressed[i] = most_frequent_char;
    }

    // Append remaining characters
    strcat(decompressed, &compressed[2]);
    return decompressed;
}

int main() {
    // Sample input string
    char* input = "aaabbbccccdeeeeffff";

    // Compress the input string
    char* compressed = compress(input);
    printf("Compressed string: %s\n", compressed);

    // Decompress the compressed string
    char* decompressed = decompress(compressed);
    printf("Decompressed string: %s\n", decompressed);

    // Check if decompression is successful
    if (strcmp(input, decompressed) == 0) {
        printf("Decompression successful!\n");
    } else {
        printf("Decompression failed!\n");
    }

    // Free allocated memory
    free(compressed);
    free(decompressed);
    return 0;
}