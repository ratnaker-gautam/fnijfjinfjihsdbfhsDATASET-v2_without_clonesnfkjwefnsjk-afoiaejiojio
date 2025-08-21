//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char key[] = "SECRET KEY";
    char msg[] = "Hello, world!";
    int n = strlen(msg);
    int i, j, k, l, found = 0;
    char **arr = NULL;

    arr = (char **)malloc(n);
    for (i = 0; i < n; i++)
    {
        arr[i] = (char *)malloc(n);
    }

    k = 0;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            arr[i][j] = msg[k];
            k++;
        }
    }

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            for (l = 0; l < n; l++)
            {
                if (arr[i][j] == key[l] && found == 0)
                {
                    found = 1;
                }
            }
        }
    }

    if (found)
    {
        printf("Message found: %s", msg);
    }
    else
    {
        printf("Message not found.");
    }

    return 0;
}