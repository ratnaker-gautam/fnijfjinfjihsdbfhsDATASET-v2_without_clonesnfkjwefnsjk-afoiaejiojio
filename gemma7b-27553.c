//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

void compress(char *buffer, int buffer_size)
{
    int i = 0, j = 0, count = 1, previous_character = -1;
    char compressed_buffer[MAX_BUFFER_SIZE];

    while (i < buffer_size)
    {
        if (previous_character == buffer[i])
        {
            count++;
        }
        else
        {
            if (count > 1)
            {
                sprintf(compressed_buffer + j, "%c%d", previous_character, count);
                j += 2;
            }
            previous_character = buffer[i];
            count = 1;
        }

        i++;
    }

    if (count > 1)
    {
        sprintf(compressed_buffer + j, "%c%d", previous_character, count);
        j += 2;
    }

    buffer_size = j;

    return;
}

int main()
{
    char buffer[] = "aabbbbcccccaa";
    int buffer_size = sizeof(buffer) / sizeof(char);

    compress(buffer, buffer_size);

    printf("Compressed buffer: ");
    for (int i = 0; i < buffer_size; i++)
    {
        printf("%c", buffer[i]);
    }

    printf("\n");

    return 0;
}