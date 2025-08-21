//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress the input string
char* compress(char* input) {
    int i, j;
    char* output = malloc(strlen(input) * 2 + 1); // Allocate memory for compressed string

    strcpy(output, ""); // Initialize compressed string with an empty string

    i = 0; // Index for input string
    while (input[i]) {
        j = i + 1; // Index for comparing characters in input string
        while (input[j] && input[j] == input[i]) {
            j++; // Increment index until a different character is found
        }
        sprintf(output + strlen(output), "%d%c", j - i, input[i]); // Append count and character to compressed string
        i = j; // Update index for input string
    }

    return output; // Return compressed string
}

// Function to decompress the compressed string
char* decompress(char* input) {
    int i, j;
    char* output = malloc(strlen(input) + 1); // Allocate memory for decompressed string

    strcpy(output, ""); // Initialize decompressed string with an empty string

    i = 0; // Index for input string
    while (input[i]) {
        if (input[i] >= '0' && input[i] <= '9') { // Check if first character is a number
            j = atoi(input + i); // Convert number to integer
            while (j-- > 0 && i < strlen(input)) { // Repeat character j times
                strcat(output, input[i]); // Append character to decompressed string
                i++; // Increment index for input string
            }
        } else {
            strcat(output, input[i]); // Append character to decompressed string
            i++; // Increment index for input string
        }
    }

    return output; // Return decompressed string
}

int main() {
    char* input = "Cyberpunk Compression Algorithm";
    char* compressed = compress(input);
    char* decompressed = decompress(compressed);

    printf("Input string: %s\n", input);
    printf("Compressed string: %s\n", compressed);
    printf("Decompressed string: %s\n", decompressed);

    free(compressed); // Free memory allocated for compressed string
    free(decompressed); // Free memory allocated for decompressed string

    return 0;
}