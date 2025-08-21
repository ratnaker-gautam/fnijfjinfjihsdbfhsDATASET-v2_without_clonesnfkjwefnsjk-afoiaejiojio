//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024

// Function prototypes
void compress(const char *input, char *output);
void decompress(const char *input, char *output);
void handleError(const char *message);

int main() {
    char input[MAX_INPUT_SIZE];
    char compressed[MAX_INPUT_SIZE];
    char decompressed[MAX_INPUT_SIZE];

    printf("Enter a string to compress (max length %d): ", MAX_INPUT_SIZE - 1);
    if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL) {
        handleError("Input error.");
    }
    
    // Remove newline character from input if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    compress(input, compressed);
    printf("Compressed result: %s\n", compressed);

    decompress(compressed, decompressed);
    printf("Decompressed result: %s\n", decompressed);

    return 0;
}

void compress(const char *input, char *output) {
    int count, i, j = 0;
    size_t len = strlen(input);

    for (i = 0; i < len; i++) {
        count = 1;
        // Count occurrences of the same character
        while (i + 1 < len && input[i] == input[i + 1]) {
            count++;
            i++;
        }
        // Append current character and count to output
        j += sprintf(output + j, "%c%d", input[i], count);
    }
    output[j] = '\0'; // Null-terminate the output string
}

void decompress(const char *input, char *output) {
    int count, j = 0;
    size_t len = strlen(input);

    for (int i = 0; i < len; i++) {
        char ch = input[i];
        // Move to the next character to read the count
        i++;
        count = 0;

        // Build the count
        while (i < len && input[i] >= '0' && input[i] <= '9') {
            count = count * 10 + (input[i] - '0');
            i++;
        }
        // Go back one step as for loop will increment it
        i--;

        // Append character 'count' times to output
        for (int k = 0; k < count; k++) {
            output[j++] = ch;
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

void handleError(const char *message) {
    fprintf(stderr, "%s\n", message);
    exit(EXIT_FAILURE);
}