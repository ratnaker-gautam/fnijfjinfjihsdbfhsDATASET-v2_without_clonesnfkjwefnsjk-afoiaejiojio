//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: enthusiastic
#include <stdio.h>
#include <string.h>

#define MAX 1024

void compress(char *str)
{
    int i, j, count = 1, len = strlen(str);
    char buf[MAX], temp[MAX];

    for (i = 0; i < len - 1; i++)
    {
        for (j = i + 1; j < len && str[i] == str[j]; j++)
        {
            count++;
        }

        if (count > 1)
        {
            sprintf(temp, "%c(%d)", str[i], count);
            strcat(buf, temp);
        }
        else
        {
            buf[0] = str[i];
        }

        count = 1;
    }

    str = buf;
    len = strlen(str);

    printf("Compressed string: ");
    for (i = 0; i < len; i++)
    {
        printf("%c", str[i]);
    }

    printf("\n");
}

int main()
{
    char str[] = "aabbbbcccccaa";

    compress(str);

    return 0;
}