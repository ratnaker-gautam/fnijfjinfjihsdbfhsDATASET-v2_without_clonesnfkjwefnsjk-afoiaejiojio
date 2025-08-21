//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define MAX 1024

void compress(char *str)
{
    int i = 0, j = 0, count = 1, size = 0;
    char temp[MAX];

    while (str[i] != '\0')
    {
        temp[j] = str[i];
        i++;

        if (str[i] == str[i - 1])
        {
            count++;
        }
        else
        {
            if (count > 1)
            {
                sprintf(str + size, "%c%d", temp[j], count);
                size += 2;
            }
            else
            {
                str[size] = temp[j];
                size++;
            }
            count = 1;
        }
    }

    str[size] = '\0';

    return;
}

int main()
{
    char str[] = "aabbbbcccccaa";

    compress(str);

    printf("%s", str);

    return 0;
}