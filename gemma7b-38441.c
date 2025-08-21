//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define MAX 1024

void compress(char *buf, int len)
{
    int i, j, count = 0, prev = -1, run_length = 0;
    char *dst = buf;

    for (i = 0; i < len; i++)
    {
        if (prev == buf[i])
        {
            run_length++;
        }
        else
        {
            if (run_length)
            {
                *dst++ = (run_length << 2) | prev;
            }
            prev = buf[i];
            run_length = 1;
        }

        if (i == len - 1)
        {
            *dst++ = (run_length << 2) | prev;
        }
    }

    *dst = NULL;
    return;
}

int main()
{
    char buf[] = "aabbbbcccccaa";
    int len = sizeof(buf) - 1;

    compress(buf, len);

    printf("Compressed data: ");
    for (int i = 0; buf[i] != NULL; i++)
    {
        printf("%c ", buf[i]);
    }

    printf("\n");

    return 0;
}