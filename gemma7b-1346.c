//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: multiplayer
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
    int i;

    // Receive data from client
    printf("Enter the data you want to compress: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Calculate the size of the buffer
    buffer_size = strlen(buffer) + 1;

    // Compress the data
    for (i = 0; i < buffer_size; i++)
    {
        // Count the number of consecutive occurrences of each character
        int count = 1;
        char current_char = buffer[i];
        while (i + 1 < buffer_size && buffer[i + 1] == current_char)
        {
            count++;
            i++;
        }

        // Write the character and its count to the compressed buffer
        compressed_buffer[compressed_size] = current_char;
        compressed_size++;
        compressed_buffer[compressed_size] = count;
        compressed_size++;
    }

    // Calculate the size of the compressed data
    compressed_size = (compressed_size - 1) / 2 + 1;

    // Send the compressed data to the client
    printf("The compressed data is: ");
    for (i = 0; i < compressed_size; i++)
    {
        printf("%c%d ", compressed_buffer[i], compressed_buffer[i + 1]);
    }

    return 0;
}