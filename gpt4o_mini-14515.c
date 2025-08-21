//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compress(const char *input, char *output) {
    int count;
    int length = strlen(input);
    int outIndex = 0;

    for (int i = 0; i < length; i++) {
        count = 1;

        // Count occurrences of the current character
        while (i + 1 < length && input[i] == input[i + 1]) {
            count++;
            i++;
        }

        // Store the character and its count in the output
        outIndex += sprintf(output + outIndex, "%c%d", input[i], count);
    }
}

void decompress(const char *input, char *output) {
    int outIndex = 0;
    char ch;

    for (int i = 0; input[i] != '\0'; i++) {
        // Read the character
        ch = input[i];

        // Move to the next character to read the count
        i++;
        int count = 0;

        // Read the number (count of occurrences)
        while (input[i] >= '0' && input[i] <= '9') {
            count = count * 10 + (input[i] - '0');
            i++;
        }
        i--;

        // Append the character 'count' times to the output
        for (int j = 0; j < count; j++) {
            output[outIndex++] = ch;
        }
    }
    output[outIndex] = '\0'; // Null-terminate the output string
}

int main() {
    char input[100];
    char compressed[200];
    char decompressed[100];

    printf("Welcome to the Compression Adventure!\n");
    printf("Enter a string to compress: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character from fgets
    input[strcspn(input, "\n")] = 0;

    printf("Compressing your string...\n");
    compress(input, compressed);
    printf("Compressed String: %s\n", compressed);

    printf("Now, let's decompress it!\n");
    decompress(compressed, decompressed);
    printf("Decompressed String: %s\n", decompressed);

    return 0;
}