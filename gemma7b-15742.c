//Gemma-7B DATASET v1.0 Category: Data mining ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX 1000

void find_similar(char *str1, char *str2)
{
    int i, j, k, l, d = 0;
    char **arr = NULL;
    int **mat = NULL;

    l = strlen(str1);
    mat = (int **)malloc(l * sizeof(int *) + 1);
    for (i = 0; i < l; i++)
    {
        mat[i] = (int *)malloc((l + 1) * sizeof(int) + 1);
    }

    arr = (char **)malloc((l + 1) * sizeof(char *) + 1);
    for (i = 0; i < l; i++)
    {
        arr[i] = (char *)malloc((l + 1) * sizeof(char) + 1);
    }

    for (i = 0; i < l; i++)
    {
        for (j = 0; j < l; j++)
        {
            mat[i][j] = 0;
            for (k = 0; k < l; k++)
            {
                if (str1[i] == str2[k] && str2[k] == str1[j])
                {
                    mat[i][j]++;
                }
            }
        }
    }

    for (i = 0; i < l; i++)
    {
        for (j = 0; j < l; j++)
        {
            if (mat[i][j] > d)
            {
                d = mat[i][j];
            }
        }
    }

    printf("The similarity between %s and %s is %d%%.\n", str1, str2, d);

    for (i = 0; i < l; i++)
    {
        free(arr[i]);
        free(mat[i]);
    }
    free(arr);
    free(mat);
}

int main()
{
    char str1[] = "Hello, world!";
    char str2[] = "Hello, friend!";

    find_similar(str1, str2);

    return 0;
}