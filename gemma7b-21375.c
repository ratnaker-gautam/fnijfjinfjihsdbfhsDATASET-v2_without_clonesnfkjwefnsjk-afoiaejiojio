//Gemma-7B DATASET v1.0 Category: Data mining ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 100

void main()
{
    int i, j, k, l, n, m, count = 0, flag = 0;
    char str[MAX_SIZE], **arr = NULL, **ptr = NULL;

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    arr = (char **)malloc(n * sizeof(char *));
    ptr = (char **)malloc(n * sizeof(char *));

    for (i = 0; i < n; i++)
    {
        arr[i] = (char *)malloc(MAX_SIZE * sizeof(char));
        ptr[i] = (char *)malloc(MAX_SIZE * sizeof(char));
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter the text for element %d: ", i + 1);
        scanf("%s", arr[i]);
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter the pattern for element %d: ", i + 1);
        scanf("%s", ptr[i]);
    }

    for (i = 0; i < n; i++)
    {
        for (j = 0; ptr[i][j] != '\0'; j++)
        {
            for (k = 0; arr[i][k] != '\0'; k++)
            {
                if (ptr[i][j] == arr[i][k])
                {
                    count++;
                }
            }
        }
    }

    for (i = 0; i < n; i++)
    {
        printf("Number of occurrences of pattern %s in element %d: %d\n", ptr[i], i + 1, count);
        count = 0;
    }

    for (i = 0; i < n; i++)
    {
        free(arr[i]);
        free(ptr[i]);
    }

    free(arr);
    free(ptr);

    return 0;
}