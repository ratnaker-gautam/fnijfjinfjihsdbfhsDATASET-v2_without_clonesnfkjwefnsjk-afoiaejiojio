//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress the input string
char* compress(char* input) {
    int i, j;
    char* output = (char*)malloc(strlen(input) + 1); // Allocate memory for the output string
    output[0] = '\0'; // Initialize the output string with a null character
    i = 0; // Initialize the index for the input string
    while (input[i]) {
        j = 0; // Initialize the index for the output string
        while (input[i] == input[i + j]) {
            j++; // Increment the index until a mismatch is found
        }
        sprintf(&output[strlen(output)], "%d%c", j, input[i]); // Append the character and its count to the output string
        i += j; // Move the input index to the next unique character
    }
    return output; // Return the compressed string
}

// Function to decompress the input string
char* decompress(char* input) {
    int i, j;
    char* output = (char*)malloc(strlen(input) + 1); // Allocate memory for the output string
    output[0] = '\0'; // Initialize the output string with a null character
    i = 0; // Initialize the index for the input string
    while (input[i]) {
        if (input[i] >= '0' && input[i] <= '9') {
            j = input[i] - '0'; // Convert the character to an integer
            while (j-- > 0 && i < strlen(input)) {
                output[strlen(output)] = input[i]; // Append the character to the output string
                i++; // Move the input index to the next character
            }
        } else {
            output[strlen(output)] = input[i]; // Append the character to the output string
            i++; // Move the input index to the next character
        }
    }
    return output; // Return the decompressed string
}

int main() {
    char* input = "aaabbbbbccccddddeeeeeeee";
    char* compressed = compress(input);
    printf("Compressed string: %s\n", compressed);
    char* decompressed = decompress(compressed);
    printf("Decompressed string: %s\n", decompressed);
    free(compressed); // Free the memory allocated for the compressed string
    free(decompressed); // Free the memory allocated for the decompressed string
    return 0;
}