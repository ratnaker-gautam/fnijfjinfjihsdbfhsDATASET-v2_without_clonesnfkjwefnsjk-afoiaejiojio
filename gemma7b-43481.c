//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: optimized
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char compressed_buffer[MAX_BUFFER_SIZE];
    int buffer_size = 0;
    int compressed_size = 0;

    // Read input data
    printf("Enter text: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Calculate buffer size
    buffer_size = strlen(buffer) + 1;

    // Compress data
    compress(buffer, compressed_buffer, buffer_size, &compressed_size);

    // Print compressed data
    printf("Compressed text: ");
    printf("%s", compressed_buffer);

    printf("\n");

    return 0;
}

void compress(char *buffer, char *compressed_buffer, int buffer_size, int *compressed_size)
{
    int i, j;
    int run_length = 1;
    char current_char = buffer[0];

    *compressed_size = 0;

    for (i = 1; i < buffer_size; i++)
    {
        if (buffer[i] == current_char)
        {
            run_length++;
        }
        else
        {
            compressed_buffer[*compressed_size] = current_char;
            compressed_buffer[*compressed_size + 1] = run_length;
            *compressed_size += 2;
            current_char = buffer[i];
            run_length = 1;
        }
    }

    compressed_buffer[*compressed_size] = current_char;
    compressed_buffer[*compressed_size + 1] = run_length;
    *compressed_size += 2;
}