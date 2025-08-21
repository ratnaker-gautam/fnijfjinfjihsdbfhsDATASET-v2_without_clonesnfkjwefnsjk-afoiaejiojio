//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1024

int main()
{
    char str[] = "This is a sample string that will be compressed.";
    int str_size = strlen(str) + 1;

    // Allocate memory for compressed data
    int compressed_size = str_size * 2;
    char compressed_data[compressed_size];

    // Perform compression
    compress(str, str_size, compressed_data, &compressed_size);

    // Print compressed data
    printf("Compressed data: ");
    for (int i = 0; i < compressed_size; i++)
    {
        printf("%c ", compressed_data[i]);
    }

    printf("\n");

    return 0;
}

int compress(char *str, int str_size, char *compressed_data, int *compressed_size)
{
    int i = 0, j = 0, count = 1;
    char previous_char = str[0];

    *compressed_size = str_size * 2;

    while (i < str_size)
    {
        char current_char = str[i];

        if (current_char == previous_char)
        {
            count++;
        }
        else
        {
            compressed_data[j++] = previous_char;
            compressed_data[j++] = count - 1;

            previous_char = current_char;
            count = 1;
        }

        i++;
    }

    compressed_data[j++] = previous_char;
    compressed_data[j++] = count - 1;

    return 0;
}