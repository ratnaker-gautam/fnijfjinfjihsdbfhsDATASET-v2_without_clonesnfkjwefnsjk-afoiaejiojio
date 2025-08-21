//Gemma-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000

int main()
{
    char str1[MAX], str2[MAX];
    int i, j, dist, n1, n2;

    printf("Enter the first string: ");
    fgets(str1, MAX, stdin);

    printf("Enter the second string: ");
    fgets(str2, MAX, stdin);

    n1 = strlen(str1);
    n2 = strlen(str2);

    dist = levenshtein(str1, str2, n1, n2);

    printf("The Levenshtein distance is: %d\n", dist);

    return 0;
}

int levenshtein(char *str1, char *str2, int n1, int n2)
{
    int matrix[n1 + 1][n2 + 1];
    int i, j, d, min;

    for (i = 0; i <= n1; i++)
    {
        matrix[i][0] = i;
    }

    for (j = 0; j <= n2; j++)
    {
        matrix[0][j] = j;
    }

    for (i = 1; i <= n1; i++)
    {
        for (j = 1; j <= n2; j++)
        {
            d = abs(str1[i - 1] - str2[j - 1]) + 1;
            min = matrix[i - 1][j] + d;
            matrix[i][j] = min;
        }
    }

    return matrix[n1][n2];
}