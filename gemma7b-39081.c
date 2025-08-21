//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    // Define the input buffer
    char input_buffer[MAX_BUFFER_SIZE];

    // Get the input data from the user
    printf("Enter data: ");
    scanf("%s", input_buffer);

    // Calculate the compressed data length
    int compressed_length = calculate_compressed_length(input_buffer);

    // Allocate the compressed data buffer
    char* compressed_data = malloc(compressed_length);

    // Compress the data
    compress(input_buffer, compressed_data);

    // Print the compressed data
    printf("Compressed data: ");
    for (int i = 0; i < compressed_length; i++)
    {
        printf("%c ", compressed_data[i]);
    }

    // Free the allocated memory
    free(compressed_data);

    return 0;
}

int calculate_compressed_length(char* buffer)
{
    int length = 0;
    for (int i = 0; buffer[i] != '\0'; i++)
    {
        length++;
    }

    return length;
}

void compress(char* input_buffer, char* compressed_data)
{
    int i = 0;
    int j = 0;

    // Calculate the number of repeated characters
    for (int k = 0; input_buffer[k] != '\0'; k++)
    {
        int repetitions = 1;
        for (int l = k + 1; input_buffer[l] == input_buffer[k] && l < MAX_BUFFER_SIZE; l++)
        {
            repetitions++;
        }

        // Write the character and its number of repetitions
        compressed_data[i++] = input_buffer[k];
        compressed_data[i++] = repetitions;
    }

    // Write the end-of-file marker
    compressed_data[i] = '\0';
}