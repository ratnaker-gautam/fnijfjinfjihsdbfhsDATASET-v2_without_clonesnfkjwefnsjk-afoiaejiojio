//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: interoperable
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char compressed_buffer[MAX_BUFFER_SIZE];
    int buffer_size = 0;

    // Read data from input
    printf("Enter data: ");
    scanf("%s", buffer);

    // Calculate the size of the buffer
    buffer_size = strlen(buffer) + 1;

    // Compress the data
    compress(buffer, compressed_buffer, buffer_size);

    // Print the compressed data
    printf("Compressed data: ");
    printf("%s", compressed_buffer);

    return 0;
}

void compress(char *buffer, char *compressed_buffer, int buffer_size)
{
    int i = 0;
    int j = 0;
    int count = 1;

    // Iterate over the buffer
    for (i = 0; i < buffer_size - 1; i++)
    {
        // Compare the current character with the previous character
        if (buffer[i] == buffer[i - 1])
        {
            // Increment the count
            count++;
        }
        else
        {
            // Write the character and the count to the compressed buffer
            compressed_buffer[j++] = buffer[i];
            compressed_buffer[j++] = count;
            count = 1;
        }
    }

    // Write the remaining character and the count to the compressed buffer
    compressed_buffer[j++] = buffer[buffer_size - 1];
    compressed_buffer[j++] = count;
}