//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 4096

void compress(char *buffer, int buffer_size)
{
    int i = 0, j = 0, count = 1, repeat = 0;
    char previous_char = '\0';

    for (i = 0; i < buffer_size; i++)
    {
        if (buffer[i] == previous_char)
        {
            repeat++;
        }
        else
        {
            if (repeat)
            {
                buffer[j++] = repeat + 'a' - 1;
            }
            buffer[j++] = buffer[i];
            previous_char = buffer[i];
            repeat = 1;
        }
    }

    if (repeat)
    {
        buffer[j++] = repeat + 'a' - 1;
    }

    buffer_size = j;
}

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "aabbbbcccccaa";
    int buffer_size = sizeof(buffer);

    compress(buffer, buffer_size);

    printf("Compressed buffer: ");
    for (int i = 0; i < buffer_size; i++)
    {
        printf("%c ", buffer[i]);
    }

    printf("\n");

    printf("Original buffer size: %d", buffer_size);

    printf("\n");

    printf("Compressed buffer size: %d", buffer_size);

    return 0;
}