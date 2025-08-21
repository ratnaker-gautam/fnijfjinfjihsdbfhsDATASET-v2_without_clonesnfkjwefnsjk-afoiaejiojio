//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Artistic poem to describe the compression process */
#define TITLE "The Compression Canvas"
#define AUTHOR "By the Essence of Algorithms"
#define VERSION "v1.0"

void print_header() {
    printf("%s\n%s\n%s\n", TITLE, AUTHOR, VERSION);
    printf("========================================\n");
}

void print_footer() {
    printf("========================================\n");
    printf("End of Compression Journey\n");
}

char* compress(const char *input) {
    size_t length = strlen(input);
    if (length == 0) return "";

    char *compressed = (char *)malloc(length * 2 + 1);  // Maximum possible size
    if (!compressed) return NULL;
    
    int index = 0;
    for (size_t i = 0; i < length; i++) {
        // Count occurrences of the current character
        char currentChar = input[i];
        int count = 1;
        while (i + 1 < length && input[i + 1] == currentChar) {
            i++;
            count++;
        }
        // Store the character and its count in the compressed string
        index += snprintf(&compressed[index], length * 2 - index + 1, "%c%d", currentChar, count);
    }
    return compressed;
}

char* decompress(const char *compressed) {
    size_t length = strlen(compressed);
    char *decompressed = (char *)malloc(length * 2);  // Maximum estimate
    if (!decompressed) return NULL;

    int index = 0;
    for (size_t i = 0; i < length; i++) {
        char currentChar = compressed[i++];
        // Read the number after the character
        int count = 0;
        while (i < length && compressed[i] >= '0' && compressed[i] <= '9') {
            count = count * 10 + (compressed[i] - '0');
            i++;
        }
        // Add current characters to the decompressed string
        for (int j = 0; j < count; j++) {
            decompressed[index++] = currentChar;
        }
        i--;  // Step back to correct position for outer loop
    }
    decompressed[index] = '\0';
    return decompressed;
}

int main() {
    print_header();

    // The input string – a tapestry of characters
    const char *input = "aaabbbccccccddddaa";
    printf("Original: %s\n", input);

    // Compression step
    char *compressed = compress(input);
    if (compressed) {
        printf("Compressed: %s\n", compressed);
    } else {
        printf("Compression failed!\n");
    }

    // Decompression step
    char *decompressed = decompress(compressed);
    if (decompressed) {
        printf("Decompressed: %s\n", decompressed);
    } else {
        printf("Decompression failed!\n");
    }

    // Cleanup
    free(compressed);
    free(decompressed);
    
    print_footer();
    return 0;
}