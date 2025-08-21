//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A simple structure to represent our compressed data
typedef struct CompressedData {
    char *data;
    int length;
} CompressedData;

// Function to perform simple run-length encoding compression
CompressedData runLengthEncode(const char *input) {
    int n = strlen(input);
    if (n == 0) {
        CompressedData result = {NULL, 0};
        return result;
    }

    // Buffer to hold compressed data
    char *compressed = (char *)malloc(2 * n + 1);
    int count = 1, index = 0;

    for (int i = 1; i <= n; i++) {
        if (input[i] == input[i - 1]) {
            count++;
        } else {
            // Store the current character and its count
            index += sprintf(compressed + index, "%c%d", input[i - 1], count);
            count = 1; // Reset count
        }
    }

    CompressedData result = {compressed, index};
    return result;
}

// Function to decompress the run-length encoded string
char *runLengthDecode(const char *input) {
    int n = strlen(input);
    
    // Allocate maximum possible size for the decompressed string (worst case)
    char *decompressed = (char *)malloc(2 * n + 1);
    int index = 0;

    for (int i = 0; i < n; i++) {
        char ch = input[i];
        i++; // Move to the digit
        int count = 0;
        // Extract the count (handle multiple digits)
        while (i < n && isdigit(input[i])) {
            count = count * 10 + (input[i] - '0');
            i++;
        }
        i--; // To backtrack the extra increment

        // Append the character 'count' times
        for (int j = 0; j < count; j++) {
            decompressed[index++] = ch;
        }
    }
    decompressed[index] = '\0'; // Null-terminate the string
    return decompressed;
}

// Function to clean up allocated memory
void cleanup(CompressedData *data) {
    free(data->data);
    data->data = NULL;
    data->length = 0;
}

// An engaging introduction with a thought-provoking mystery
void introduceMystery() {
    printf("In the swirling mists of London, a peculiar case came to light.\n");
    printf("A series of thefts left society's elite perplexed and distressed.\n");
    printf("Sherlock Holmes, with his keen intellect, became intrigued.\n");
    printf("He suspected the method of communication used by the thief was cunningly disguised.\n");
    printf("And so, he turned to the mighty art of compression to unveil the truth.\n\n");
}

int main() {
    introduceMystery();
    
    char original[] = "WWWWWWaaaabbbcccddeee";
    printf("Original string: %s\n", original);

    // Perform the compression
    CompressedData compressed = runLengthEncode(original);
    printf("Compressed string: %.*s\n", compressed.length, compressed.data);

    // Decompress the string
    char *decompressed = runLengthDecode(compressed.data);
    printf("Decompressed string: %s\n", decompressed);

    // Clean up
    cleanup(&compressed);
    free(decompressed);

    printf("Through the lens of deduction, the mystery was solved,\n");
    printf("And the art of compression became an unexpected ally.\n");
    return 0;
}