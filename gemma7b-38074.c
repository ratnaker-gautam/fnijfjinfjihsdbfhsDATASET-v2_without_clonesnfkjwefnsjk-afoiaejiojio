//Gemma-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: configurable
#include <stdio.h>
#include <string.h>

#define MAX_DISTANCE 10

int levenshtein_distance(char *str1, char *str2)
{
    int i, j, d, min_distance = MAX_DISTANCE;
    int **distance = (int **)malloc((str1) ? strlen(str1) + 1 : 0);
    for (i = 0; i <= str1 ? strlen(str1) : 0; i++)
    {
        distance[i] = (int *)malloc((str2) ? strlen(str2) + 1 : 0);
        for (j = 0; j <= str2 ? strlen(str2) : 0; j++)
        {
            distance[i][j] = MAX_DISTANCE;
        }
    }

    distance[0][0] = 0;

    for (i = 0; i <= str1 ? strlen(str1) : 0; i++)
    {
        distance[i][0] = i;
    }

    for (j = 0; j <= str2 ? strlen(str2) : 0; j++)
    {
        distance[0][j] = j;
    }

    for (i = 1; i <= str1 ? strlen(str1) : 0; i++)
    {
        for (j = 1; j <= str2 ? strlen(str2) : 0; j++)
        {
            d = abs(distance[i - 1][j] - distance[i - 1][0]) + abs(distance[i][0] - distance[0][j]) + 1;
            distance[i][j] = d < distance[i][j] ? d : distance[i][j];
        }
    }

    min_distance = distance[str1 ? strlen(str1) : 0][str2 ? strlen(str2) : 0];

    free(distance);

    return min_distance;
}

int main()
{
    char *str1 = "abc";
    char *str2 = "bcd";

    int distance = levenshtein_distance(str1, str2);

    printf("The Levenshtein distance between %s and %s is %d.", str1, str2, distance);

    return 0;
}