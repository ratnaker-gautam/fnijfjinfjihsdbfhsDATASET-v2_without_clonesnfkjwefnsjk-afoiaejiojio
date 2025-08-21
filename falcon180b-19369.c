//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress the input string using run-length encoding
void compress(char* input, char** output) {
    int i = 0, j = 0;
    char* temp = (char*) malloc(strlen(input) + 1);

    // Copy the input string to a temporary buffer
    strcpy(temp, input);

    // Initialize the output buffer with a null character
    *output = (char*) malloc(strlen(input) + 1);
    (*output)[0] = '\0';

    while (temp[i]) {
        int count = 1;

        // Count the number of consecutive occurrences of the current character
        while (temp[i] == temp[i + 1]) {
            count++;
            i++;
        }

        // Append the character and its count to the output buffer
        sprintf(*output + j, "%d%c", count, temp[i]);
        j += strlen(*output + j);
        i++;
    }

    // Free the temporary buffer
    free(temp);
}

// Function to decompress the compressed input string
void decompress(char* input, char** output) {
    int i = 0, j = 0;
    char* temp = (char*) malloc(strlen(input) + 1);

    // Copy the input string to a temporary buffer
    strcpy(temp, input);

    // Initialize the output buffer with a null character
    *output = (char*) malloc(strlen(input) * 10 + 1);
    (*output)[0] = '\0';

    while (temp[i]) {
        int count = 0;

        // Extract the character and its count from the input string
        sscanf(temp + i, "%d%n", &count, &i);

        // Append the character to the output buffer
        while (count--) {
            sprintf(*output + j, "%c", temp[i]);
            j++;
            i++;
        }
    }

    // Free the temporary buffer
    free(temp);
}

int main() {
    char* input = "aaabbbbbcc";
    char* compressed = NULL;
    char* decompressed = NULL;

    // Compress the input string
    compress(input, &compressed);
    printf("Compressed string: %s\n", compressed);

    // Decompress the compressed string
    decompress(compressed, &decompressed);
    printf("Decompressed string: %s\n", decompressed);

    return 0;
}