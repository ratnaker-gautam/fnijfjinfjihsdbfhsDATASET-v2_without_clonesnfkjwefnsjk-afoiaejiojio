//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compressString(const char *input, char *output) {
    int count;
    int j = 0; // to track the position in the output string
    int len = strlen(input);

    for (int i = 0; i < len; i++) {
        // Initialize count for each character
        count = 1;

        // Count occurrences of the current character
        while (i + 1 < len && input[i] == input[i + 1]) {
            count++;
            i++;
        }

        // Append the character and its count to the output
        output[j++] = input[i];
        output[j++] = count + '0'; // Convert count to character
    }
    output[j] = '\0'; // Null-terminate the output string
}

// Function to calculate the decompressed size
int getDecompressedSize(const char *input) {
    int size = 0;

    for (int i = 0; input[i] != '\0'; i += 2) {
        size += input[i + 1] - '0'; // Accumulate the count
    }

    return size;
}

void decompressString(const char *input, char *output) {
    int j = 0; // to track the position in the output string

    for (int i = 0; input[i] != '\0'; i += 2) {
        char currentChar = input[i];
        int count = input[i + 1] - '0'; // Convert character back to integer

        for (int k = 0; k < count; k++) {
            output[j++] = currentChar; // Repeat character by count
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    char originalString[100];
    char compressedString[200];
    char decompressedString[100];

    printf("Enter a string to compress: ");
    fgets(originalString, 100, stdin);
    
    // Removing newline character if present
    size_t len = strlen(originalString);
    if (len > 0 && originalString[len - 1] == '\n') {
        originalString[len - 1] = '\0';
    }

    // Compress the string
    compressString(originalString, compressedString);
    printf("Compressed string: %s\n", compressedString);

    // Decompress the string
    decompressString(compressedString, decompressedString);
    printf("Decompressed string: %s\n", decompressedString);

    // Validate if the decompressed string matches the original
    if (strcmp(originalString, decompressedString) == 0) {
        printf("Success: The decompressed string matches the original.\n");
    } else {
        printf("Error: The decompressed string does not match the original.\n");
    }

    return 0;
}