//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform Run-Length Encoding (RLE) compression
char* compress(const char *input) {
    int n = strlen(input);
    char *compressed = (char *)malloc(2 * n + 1); // Maximum size is 2*n + 1 (for null-terminator)
    if (!compressed) {
        perror("Unable to allocate memory for compression");
        exit(EXIT_FAILURE);
    }

    int count = 1, index = 0;

    for (int i = 1; i <= n; i++) {
        if (input[i] == input[i - 1]) {
            count++;
        } else {
            // Append current character and its count to compressed string
            index += sprintf(&compressed[index], "%c%d", input[i - 1], count);
            count = 1; // Reset count for the next character
        }
    }
    
    // Null-terminate the compressed string
    compressed[index] = '\0';
    return compressed;
}

// Function to perform RLE decompression
char* decompress(const char *input) {
    int n = strlen(input);
    char *decompressed = (char *)malloc(n * 10 + 1); // Maximum possible size
    if (!decompressed) {
        perror("Unable to allocate memory for decompression");
        exit(EXIT_FAILURE);
    }

    int index = 0;

    for (int i = 0; i < n; i++) {
        char ch = input[i];
        i++;
        
        // Read the number of repetitions
        int count = 0;
        while (i < n && isdigit(input[i])) {
            count = count * 10 + (input[i] - '0');
            i++;
        }
        
        // Append the character 'count' times to decompressed string
        for (int j = 0; j < count; j++) {
            decompressed[index++] = ch;
        }
        
        i--; // Adjust index since loop will increment i as well
    }

    // Null-terminate the decompressed string
    decompressed[index] = '\0';
    return decompressed;
}

int main() {
    const char *original = "aaabbbcccaaaadddddeeeeee";
    printf("Original String: %s\n", original);

    char *compressed = compress(original);
    printf("Compressed String: %s\n", compressed);

    char *decompressed = decompress(compressed);
    printf("Decompressed String: %s\n", decompressed);

    // Free allocated memory
    free(compressed);
    free(decompressed);

    return 0;
}