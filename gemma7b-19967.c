//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char compressed_buffer[MAX_BUFFER_SIZE];
    int buffer_size = 0;
    int compressed_size = 0;

    // Get the input text from the user
    printf("Enter text: ");
    getline(buffer, MAX_BUFFER_SIZE, stdin);

    // Calculate the size of the input text
    buffer_size = strlen(buffer) + 1;

    // Compress the text
    compress(buffer, compressed_buffer, &compressed_size, buffer_size);

    // Print the compressed text
    printf("Compressed text: ");
    printf("%s", compressed_buffer);

    // Calculate the compression ratio
    float compression_ratio = (float)buffer_size / (float)compressed_size;

    // Print the compression ratio
    printf("\nCompression ratio: %.2f", compression_ratio);

    return 0;
}

int compress(char *buffer, char *compressed_buffer, int *compressed_size, int buffer_size)
{
    int i = 0;
    int j = 0;
    int count = 1;
    char previous_character = '\0';

    // Iterate over the input text
    for (i = 0; i < buffer_size; i++)
    {
        // If the current character is the same as the previous character, increment the count
        if (buffer[i] == previous_character)
        {
            count++;
        }
        else
        {
            // If the count is greater than 1, write the character and its count to the compressed buffer
            if (count > 1)
            {
                compressed_buffer[j] = previous_character;
                compressed_buffer[j + 1] = count - 1;
                j += 2;
            }
            // Write the character to the compressed buffer
            compressed_buffer[j] = buffer[i];
            j++;
            // Reset the count to 1
            count = 1;
        }
        previous_character = buffer[i];
    }

    // If the count is greater than 1 at the end of the input text, write the character and its count to the compressed buffer
    if (count > 1)
    {
        compressed_buffer[j] = previous_character;
        compressed_buffer[j + 1] = count - 1;
        j += 2;
    }

    // Calculate the size of the compressed text
    *compressed_size = j;

    return 0;
}