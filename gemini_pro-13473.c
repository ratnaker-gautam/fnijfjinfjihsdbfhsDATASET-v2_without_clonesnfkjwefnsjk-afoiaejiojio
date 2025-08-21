//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int levenshtein(char *s1, char *s2)
{
    int len1 = strlen(s1);
    int len2 = strlen(s2);

    int matrix[len1 + 1][len2 + 1];

    for (int i = 0; i <= len1; i++)
    {
        matrix[i][0] = i;
    }

    for (int j = 0; j <= len2; j++)
    {
        matrix[0][j] = j;
    }

    for (int i = 1; i <= len1; i++)
    {
        for (int j = 1; j <= len2; j++)
        {
            if (s1[i - 1] == s2[j - 1])
            {
                matrix[i][j] = matrix[i - 1][j - 1];
            }
            else
            {
                int min = matrix[i - 1][j - 1];
                if (matrix[i - 1][j] < min)
                {
                    min = matrix[i - 1][j];
                }
                if (matrix[i][j - 1] < min)
                {
                    min = matrix[i][j - 1];
                }
                matrix[i][j] = min + 1;
            }
        }
    }

    return matrix[len1][len2];
}

int main()
{
    char s1[] = "kitten";
    char s2[] = "sitting";

    int distance = levenshtein(s1, s2);

    printf("The Levenshtein distance between \"%s\" and \"%s\" is %d.\n", s1, s2,
        distance);

    return 0;
}