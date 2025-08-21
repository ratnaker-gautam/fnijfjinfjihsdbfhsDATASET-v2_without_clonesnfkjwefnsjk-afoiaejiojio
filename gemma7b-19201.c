//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int buffer_size = 0;

    // Read data from the input
    printf("Enter data: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Compress the data
    int compressed_size = compress(buffer, buffer_size);

    // Print the compressed data
    printf("Compressed data: ");
    for (int i = 0; i < compressed_size; i++)
    {
        printf("%c ", buffer[i]);
    }

    printf("\n");

    return 0;
}

int compress(char *buffer, int buffer_size)
{
    int i = 0;
    int compressed_size = 0;

    // Iterate over the buffer and count the number of consecutive repetitions of each character
    for (int j = 0; j < buffer_size; j++)
    {
        int count = 1;
        for (int k = j + 1; k < buffer_size && buffer[k] == buffer[j]; k++)
        {
            count++;
        }

        // If the character has consecutive repetitions, replace it with the character followed by the number of repetitions
        if (count > 1)
        {
            buffer[i++] = buffer[j];
            buffer[i++] = count - 1;
        }
        else
        {
            buffer[i++] = buffer[j];
        }

        compressed_size++;
    }

    return compressed_size;
}