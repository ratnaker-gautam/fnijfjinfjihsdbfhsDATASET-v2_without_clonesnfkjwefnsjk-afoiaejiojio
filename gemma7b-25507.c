//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void compress(char *buffer, int bufferSize, int *compressedSize)
{
    int i = 0, j = 0, count = 1, repeatedCharacter = 0;
    char previousCharacter = buffer[0];

    *compressedSize = 0;

    for (i = 1; i < bufferSize; i++)
    {
        if (buffer[i] == previousCharacter)
        {
            repeatedCharacter++;
        }
        else
        {
            if (repeatedCharacter > 0)
            {
                *compressedSize += 2 + repeatedCharacter - 1;
                previousCharacter = buffer[i];
                repeatedCharacter = 1;
            }
            else
            {
                previousCharacter = buffer[i];
            }
            count = 1;
        }
    }

    if (repeatedCharacter > 0)
    {
        *compressedSize += 2 + repeatedCharacter - 1;
    }

    return;
}

int main()
{
    char buffer[] = "aabbbbcccc";
    int bufferSize = sizeof(buffer) / sizeof(char);
    int compressedSize = 0;

    compress(buffer, bufferSize, &compressedSize);

    printf("Compressed size: %d", compressedSize);

    return 0;
}