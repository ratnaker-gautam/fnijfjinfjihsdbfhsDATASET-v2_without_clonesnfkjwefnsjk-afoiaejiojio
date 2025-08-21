//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: calm
#include <stdio.h>
#include <string.h>

#define MAX 1024

void compress(char *str)
{
    int i = 0, j = 0, count = 1, size = 0;
    char prev = '\0';
    char buffer[MAX];

    while (str[i] != '\0')
    {
        if (prev == str[i])
        {
            count++;
        }
        else
        {
            buffer[j++] = prev;
            buffer[j++] = count;
            prev = str[i];
            count = 1;
        }
    }

    buffer[j++] = prev;
    buffer[j++] = count;

    size = j - size;

    printf("Compressed size: %d\n", size);

    printf("Compressed string: ");
    for (i = 0; i < size; i++)
    {
        printf("%c%d ", buffer[i], buffer[i + 1]);
    }

    printf("\n");
}

int main()
{
    char str[] = "aabbbbcccccaa";

    compress(str);

    return 0;
}