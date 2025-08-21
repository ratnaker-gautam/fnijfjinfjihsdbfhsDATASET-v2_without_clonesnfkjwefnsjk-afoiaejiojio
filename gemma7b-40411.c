//Gemma-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DISTANCE 10

int levenshtein(char *s, char *t)
{
    int d[MAX_DISTANCE][MAX_DISTANCE];
    int i, j, k, min_dist = MAX_DISTANCE;

    for (i = 0; i < MAX_DISTANCE; i++)
    {
        for (j = 0; j < MAX_DISTANCE; j++)
        {
            d[i][j] = MAX_DISTANCE;
        }
    }

    for (k = 0; s[k] != '\0'; k++)
    {
        for (i = 0; t[i] != '\0'; i++)
        {
            if (s[k] == t[i])
            {
                d[i][k] = 0;
            }
            else
            {
                d[i][k] = 1;
            }
        }
    }

    for (i = 0; t[i] != '\0'; i++)
    {
        for (j = 0; s[j] != '\0'; j++)
        {
            min_dist = d[i][j] < min_dist ? d[i][j] : min_dist;
        }
    }

    return min_dist;
}

int main()
{
    char *s = "abc";
    char *t = "bcd";

    int distance = levenshtein(s, t);

    printf("The Levenshtein distance between %s and %s is %d.\n", s, t, distance);

    return 0;
}