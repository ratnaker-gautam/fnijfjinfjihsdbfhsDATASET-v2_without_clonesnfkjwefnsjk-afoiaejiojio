//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the Levenshtein distance
int levenshtein(const char *s1, const char *s2)
{
    // Initialize the distance matrix
    int n1 = strlen(s1) + 1;
    int n2 = strlen(s2) + 1;
    int matrix[n1][n2];

    for (int i = 0; i < n1; i++)
    {
        matrix[i][0] = i;
    }
    for (int j = 0; j < n2; j++)
    {
        matrix[0][j] = j;
    }

    // Calculate the distance matrix
    for (int i = 1; i < n1; i++)
    {
        for (int j = 1; j < n2; j++)
        {
            if (s1[i - 1] == s2[j - 1])
            {
                matrix[i][j] = matrix[i - 1][j - 1];
            }
            else
            {
                matrix[i][j] = 1 + fmin(matrix[i - 1][j], fmin(matrix[i][j - 1], matrix[i - 1][j - 1]));
            }
        }
    }

    // Return the distance
    return matrix[n1 - 1][n2 - 1];
}

// Function to test the Levenshtein distance
int main()
{
    // Test 1
    char *s1 = "kitten";
    char *s2 = "sitting";
    printf("Levenshtein distance between \"%s\" and \"%s\": %d\n", s1, s2, levenshtein(s1, s2));

    // Test 2
    s1 = "algorithm";
    s2 = "altruism";
    printf("Levenshtein distance between \"%s\" and \"%s\": %d\n", s1, s2, levenshtein(s1, s2));

    return 0;
}