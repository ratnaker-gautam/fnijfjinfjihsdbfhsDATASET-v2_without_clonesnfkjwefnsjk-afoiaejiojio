//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "The quick brown fox jumps over the lazy dog.";
    int buffer_size = 52;

    // Calculate the compressed data length
    int compressed_size = calculate_compressed_size(buffer, buffer_size);

    // Allocate memory for the compressed data
    char* compressed_data = malloc(compressed_size);

    // Compress the data
    compress(buffer, buffer_size, compressed_data);

    // Print the compressed data
    printf("Compressed data: ");
    for (int i = 0; i < compressed_size; i++)
    {
        printf("%c ", compressed_data[i]);
    }

    // Free the memory
    free(compressed_data);

    return 0;
}

int calculate_compressed_size(char* buffer, int buffer_size)
{
    int count = 0;
    for (int i = 0; i < buffer_size; i++)
    {
        char letter = buffer[i];
        if (i > 0 && letter == buffer[i - 1])
        {
            count--;
        }
        else
        {
            count++;
        }
    }

    return count + 1;
}

void compress(char* buffer, int buffer_size, char* compressed_data)
{
    int i = 0;
    int index = 0;
    char previous_letter = '\0';
    for (int j = 0; j < buffer_size; j++)
    {
        char letter = buffer[j];
        if (previous_letter == letter)
        {
            compressed_data[index++] = 0;
        }
        else
        {
            compressed_data[index++] = letter;
            previous_letter = letter;
        }
    }

    compressed_data[index] = '\0';
}