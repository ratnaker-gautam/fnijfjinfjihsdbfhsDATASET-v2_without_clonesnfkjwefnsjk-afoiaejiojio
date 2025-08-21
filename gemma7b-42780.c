//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    // Variables
    char input_buffer[MAX_BUFFER_SIZE];
    char output_buffer[MAX_BUFFER_SIZE];
    int input_size = 0;
    int output_size = 0;

    // Get input from the user
    printf("Enter text: ");
    scanf("%s", input_buffer);

    // Calculate input size
    input_size = strlen(input_buffer) + 1;

    // Compress the input
    compress(input_buffer, output_buffer, input_size, &output_size);

    // Print the compressed output
    printf("Compressed text: %s", output_buffer);

    // Calculate the compression ratio
    int compression_ratio = (input_size - output_size) * 100 / input_size;

    // Print the compression ratio
    printf("Compression ratio: %d%%", compression_ratio);

    return 0;
}

void compress(char *input, char *output, int input_size, int *output_size)
{
    // Variables
    int i = 0;
    int j = 0;
    char previous_character = '\0';
    int character_count = 1;

    // Iterate over the input buffer
    for (i = 0; i < input_size - 1; i++)
    {
        // Check if the current character is the same as the previous character
        if (input[i] == previous_character)
        {
            character_count++;
        }
        else
        {
            output[j++] = previous_character;
            output[j++] = character_count;
            previous_character = input[i];
            character_count = 1;
        }
    }

    // Output the remaining characters and their counts
    output[j++] = previous_character;
    output[j++] = character_count;

    // Calculate the output size
    *output_size = j;
}