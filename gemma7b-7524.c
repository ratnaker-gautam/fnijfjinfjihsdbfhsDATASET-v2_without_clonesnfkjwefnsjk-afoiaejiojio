//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];

    // Read the input text
    printf("Enter text: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Compress the text
    char compressed_buffer[MAX_BUFFER_SIZE];
    int compressed_size = compress(buffer, compressed_buffer);

    // Print the compressed text
    printf("Compressed text: ");
    for (int i = 0; i < compressed_size; i++)
    {
        printf("%c ", compressed_buffer[i]);
    }

    printf("\n");

    return 0;
}

int compress(char *buffer, char *compressed_buffer)
{
    int original_size = strlen(buffer);
    int compressed_size = 0;

    // Count the number of repeated characters
    int character_count = 1;
    for (int i = 1; buffer[i] == buffer[i - 1]; i++)
    {
        character_count++;
    }

    // Write the character and its count to the compressed buffer
    compressed_buffer[compressed_size++] = buffer[0];
    compressed_buffer[compressed_size++] = character_count - 1;

    // Iterate over the remaining characters
    for (int i = 1; i < original_size; i++)
    {
        character_count = 1;
        for (int j = i; buffer[j] == buffer[i]; j++)
        {
            character_count++;
        }

        compressed_buffer[compressed_size++] = buffer[i];
        compressed_buffer[compressed_size++] = character_count - 1;
    }

    return compressed_size;
}