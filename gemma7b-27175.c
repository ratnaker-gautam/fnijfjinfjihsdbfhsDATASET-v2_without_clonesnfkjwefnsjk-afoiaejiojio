//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: Romeo and Juliet
// Capulet and Montague, a tale of two compression algorithms.

#include <stdio.h>
#include <string.h>

// Define the Capulet algorithm (LZ77).

int capulet(char *str)
{
    int i, count = 0, previous = -1, length = strlen(str);
    for (i = 0; i < length; i++)
    {
        if (previous != str[i] && previous != -1)
        {
            count++;
            previous = str[i];
        }
        else
        {
            previous = str[i];
        }
    }
    return count;
}

// Define the Montague algorithm (LZ78).

int montague(char *str)
{
    int i, count = 0, previous = -1, length = strlen(str);
    for (i = 0; i < length; i++)
    {
        if (previous != str[i] && previous != -1)
        {
            count++;
            previous = str[i];
        }
        else
        {
            previous = str[i];
        }
    }
    return count;
}

int main()
{
    char str[] = "ROMEO AND JULIET IS A TRAGEDY";
    int capulet_count = capulet(str);
    int montague_count = montague(str);

    printf("Capulet algorithm (LZ77) compression count: %d\n", capulet_count);
    printf("Montague algorithm (LZ78) compression count: %d\n", montague_count);

    return 0;
}