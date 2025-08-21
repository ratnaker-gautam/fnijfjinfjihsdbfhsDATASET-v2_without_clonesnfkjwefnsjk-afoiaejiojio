//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>
#include <assert.h>

#define MAX_BUF_SIZE 1024

// Compresses the given input string using a simple run-length encoding algorithm
char* compress(char* input)
{
    // Allocate memory for the compressed string
    char* compressed = malloc(MAX_BUF_SIZE);
    if (!compressed)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    // Initialize the compressed string pointer
    char* compressed_ptr = compressed;

    // Loop through the input string
    char current_char = *input;
    int count = 1;
    while (*input)
    {
        // If the current character is the same as the next character, increment the count
        if (*input == current_char)
        {
            count++;
        }
        // Otherwise, write the current character and count to the compressed string
        else
        {
            *compressed_ptr++ = current_char;
            *compressed_ptr++ = count + '0';
            current_char = *input;
            count = 1;
        }
        input++;
    }

    // Write the final character and count to the compressed string
    *compressed_ptr++ = current_char;
    *compressed_ptr++ = count + '0';

    // Null-terminate the compressed string
    *compressed_ptr = '\0';

    // Return the compressed string
    return compressed;
}

int main(void)
{
    // Test the compression algorithm
    char* input = "aabcccccaaa";
    char* compressed = compress(input);
    printf("Input: %s\n", input);
    printf("Compressed: %s\n", compressed);

    // Free the memory allocated for the compressed string
    free(compressed);

    return 0;
}