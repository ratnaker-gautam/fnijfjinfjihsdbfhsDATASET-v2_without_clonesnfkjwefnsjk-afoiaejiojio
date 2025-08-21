//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define MAX 1024

void compress(char *str)
{
    int i = 0, j = 0, count = 1, size = 0, flag = 0;
    char prev = '\0';

    while (str[i] != '\0')
    {
        if (str[i] == prev)
        {
            count++;
        }
        else
        {
            if (count > 1)
            {
                size += 2 + log(count) / log(MAX);
                prev = str[i];
                count = 1;
            }
            else
            {
                prev = str[i];
                size++;
            }
        }

        i++;
    }

    if (count > 1)
    {
        size += 2 + log(count) / log(MAX);
    }

    printf("Original size: %d\n", size);
    printf("Compressed size: %d\n", size / 2);
}

int main()
{
    char str[] = "aabbbbcccc";
    compress(str);

    return 0;
}