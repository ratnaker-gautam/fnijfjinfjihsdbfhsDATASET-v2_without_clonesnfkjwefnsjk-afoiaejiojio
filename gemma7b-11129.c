//Gemma-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: recursive
#include <stdio.h>
#include <string.h>

int levshtein(char *str1, char *str2)
{
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int d[len1][len2];
    int i, j, min, k;

    for (i = 0; i < len1; i++)
    {
        for (j = 0; j < len2; j++)
        {
            if (i == 0 && j == 0)
            {
                d[i][j] = 0;
            }
            else if (i == 0)
            {
                d[i][j] = j;
            }
            else if (j == 0)
            {
                d[i][j] = i;
            }
            else
            {
                k = d[i - 1][j];
                min = d[i][j - 1];
                if (str1[i - 1] == str2[j - 1])
                {
                    min = min;
                }
                else
                {
                    min = k + 1;
                }
                d[i][j] = min;
            }
        }
    }

    return d[len1 - 1][len2 - 1];
}

int main()
{
    char str1[] = "abcde";
    char str2[] = "abcdc";

    int distance = levshtein(str1, str2);

    printf("The Levenshtein distance between %s and %s is: %d", str1, str2, distance);

    return 0;
}