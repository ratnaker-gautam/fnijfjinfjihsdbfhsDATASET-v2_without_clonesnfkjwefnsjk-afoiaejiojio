//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int buffer_size = 0;

    // Read input data from the user
    printf("Enter data: ");
    scanf("%s", buffer);

    // Calculate the compressed data size
    int compressed_size = calculate_compressed_size(buffer);

    // Allocate memory for compressed data
    char *compressed_data = malloc(compressed_size);

    // Compress the data
    compress(buffer, compressed_data);

    // Print the compressed data
    printf("Compressed data: ");
    for (int i = 0; i < compressed_size; i++)
    {
        printf("%c ", compressed_data[i]);
    }

    // Free memory
    free(compressed_data);

    return 0;
}

int calculate_compressed_size(char *buffer)
{
    int size = 0;
    for (int i = 0; buffer[i] != '\0'; i++)
    {
        size++;
    }

    return size;
}

void compress(char *buffer, char *compressed_data)
{
    int i = 0;
    int j = 0;
    char previous_character = '\0';
    int character_count = 1;

    for (i = 0; buffer[i] != '\0'; i++)
    {
        if (buffer[i] == previous_character)
        {
            character_count++;
        }
        else
        {
            compressed_data[j++] = previous_character;
            compressed_data[j++] = character_count - 1;
            previous_character = buffer[i];
            character_count = 1;
        }
    }

    compressed_data[j++] = previous_character;
    compressed_data[j++] = character_count - 1;
}