//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void compress(char *buffer, int bufferSize)
{
    int i = 0, j = 0, count = 1, frequency = 0;
    char previousChar = '\0';

    for (i = 0; i < bufferSize; i++)
    {
        if (buffer[i] == previousChar)
        {
            frequency++;
        }
        else
        {
            if (frequency)
            {
                buffer[j++] = previousChar;
                buffer[j++] = frequency;
            }
            previousChar = buffer[i];
            frequency = 1;
        }
    }

    if (frequency)
    {
        buffer[j++] = previousChar;
        buffer[j++] = frequency;
    }

    bufferSize = j;
}

int main()
{
    char buffer[] = "aabbbbccccca";
    int bufferSize = sizeof(buffer) / sizeof(char);

    compress(buffer, bufferSize);

    printf("Compressed buffer: ");
    for (int i = 0; i < bufferSize; i++)
    {
        printf("%c ", buffer[i]);
    }

    printf("\n");

    return 0;
}