//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

void compress(char *buffer, int size)
{
    int i = 0, j = 0, count = 1, repeat = 0;
    char prev = '\0';

    for (i = 0; i < size; i++)
    {
        if (buffer[i] == prev)
        {
            repeat++;
        }
        else
        {
            prev = buffer[i];
            if (repeat > 1)
            {
                sprintf(buffer + j, "%c%d", buffer[i], repeat);
                j += 2;
            }
            else
            {
                buffer[j] = buffer[i];
                j++;
            }
            repeat = 1;
        }
    }

    if (repeat > 1)
    {
        sprintf(buffer + j, "%c%d", buffer[i], repeat);
        j += 2;
    }

    buffer[j] = '\0';
}

int main()
{
    char buffer[MAX_BUFFER_SIZE];

    printf("Enter text: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    compress(buffer, strlen(buffer));

    printf("Compressed text: %s\n", buffer);

    return 0;
}