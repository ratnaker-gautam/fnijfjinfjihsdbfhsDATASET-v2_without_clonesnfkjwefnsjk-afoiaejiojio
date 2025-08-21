//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: imaginative
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char compressed_buffer[MAX_BUFFER_SIZE];
    int buffer_size = 0;
    int compressed_size = 0;

    // Read data from the user
    printf("Enter data: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Compress the data
    compress(buffer, compressed_buffer, &buffer_size, &compressed_size);

    // Print the compressed data
    printf("Compressed data: ");
    puts(compressed_buffer);

    // Print the compressed size
    printf("Compressed size: %d bytes\n", compressed_size);

    return 0;
}

int compress(char *buffer, char *compressed_buffer, int *buffer_size, int *compressed_size)
{
    int i, j, count = 0, previous_character = -1, compressed_index = 0;

    for (i = 0; i < *buffer_size; i++)
    {
        char character = buffer[i];

        // Count the occurrences of the current character
        for (j = i; j < *buffer_size && character == buffer[j]; j++)
        {
            count++;
        }

        // Store the character and its count in the compressed buffer
        compressed_buffer[compressed_index++] = character;
        compressed_buffer[compressed_index++] = count;

        // Reset the character count
        count = 0;

        // Store the previous character
        previous_character = character;
    }

    // Calculate the compressed size
    *compressed_size = compressed_index;

    return 0;
}