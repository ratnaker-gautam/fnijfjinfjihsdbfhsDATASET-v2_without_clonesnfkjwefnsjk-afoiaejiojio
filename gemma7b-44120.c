//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char compressed_buffer[MAX_BUFFER_SIZE];
    int i, j, k, compressed_size = 0, original_size = 0;

    // Get the original message from the first player
    printf("Enter your message: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Calculate the original message size
    original_size = strlen(buffer) + 1;

    // Compress the message using Run-Length Encoding (RLE)
    for (i = 0; i < original_size - 1; i++)
    {
        int repeated_chars = 1;
        for (j = i + 1; j < original_size && buffer[i] == buffer[j]; j++)
        {
            repeated_chars++;
        }

        if (repeated_chars > 1)
        {
            sprintf(compressed_buffer + compressed_size, "%c%d ", buffer[i], repeated_chars);
            compressed_size += 2;
        }
        else
        {
            compressed_buffer[compressed_size++] = buffer[i];
        }
    }

    // Send the compressed message to the second player
    printf("Your compressed message is: ");
    printf("%s", compressed_buffer);

    // Calculate the compressed message size
    compressed_size = strlen(compressed_buffer) + 1;

    // Print the compressed size
    printf("Compressed size: %d", compressed_size);

    // Calculate the compression ratio
    float compression_ratio = (float)original_size / (float)compressed_size;

    // Print the compression ratio
    printf("Compression ratio: %.2f%%", compression_ratio * 100);

    return 0;
}