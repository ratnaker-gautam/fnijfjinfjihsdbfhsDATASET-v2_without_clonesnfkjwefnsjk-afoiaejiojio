//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to compress the input string using run-length encoding
char* compress(char* input) {
    int i = 0, j = 0;
    char* output = malloc(strlen(input) + 1); // Allocate memory for the output string
    while (input[i]) {
        if (i == 0 || input[i]!= input[i-1]) {
            output[j++] = input[i]; // Copy the current character to the output string
        }
        i++;
    }
    output[j] = '\0'; // Add the terminating null character
    return output;
}

// Function to decompress the compressed input string
char* decompress(char* input) {
    int i = 0, j = 0;
    char* output = malloc(strlen(input) + 1); // Allocate memory for the output string
    while (input[i]) {
        if (isdigit(input[i])) {
            int count = input[i] - '0'; // Convert the character to an integer
            i++;
            while (count-- && i < strlen(input)) {
                output[j++] = input[i++]; // Copy the current character to the output string
            }
        } else {
            output[j++] = input[i++]; // Copy the current character to the output string
        }
    }
    output[j] = '\0'; // Add the terminating null character
    return output;
}

int main() {
    char* input = "aaabbbbbcc";
    char* compressed = compress(input);
    printf("Compressed string: %s\n", compressed);

    char* decompressed = decompress(compressed);
    printf("Decompressed string: %s\n", decompressed);

    free(compressed);
    free(decompressed);
    return 0;
}