//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: multivariable
#include <stdio.h>
#include <string.h>

// Levenshtein distance function
int levenshtein(const char *s1, const char *s2)
{
    // Create a matrix to store the distances
    int matrix[strlen(s1) + 1][strlen(s2) + 1];

    // Initialize the first row and column of the matrix
    for (int i = 0; i <= strlen(s1); i++)
    {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= strlen(s2); j++)
    {
        matrix[0][j] = j;
    }

    // Fill in the rest of the matrix
    for (int i = 1; i <= strlen(s1); i++)
    {
        for (int j = 1; j <= strlen(s2); j++)
        {
            int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;

            matrix[i][j] = min(matrix[i - 1][j] + 1,    // Deletion
                                min(matrix[i][j - 1] + 1, // Insertion
                                    matrix[i - 1][j - 1] + cost)); // Substitution
        }
    }

    // Return the distance
    return matrix[strlen(s1)][strlen(s2)];
}

// Minimum function
int min(int a, int b)
{
    if (a < b)
    {
        return a;
    }
    return b;
}

// Main function
int main()
{
    // Get the two strings from the user
    char s1[100], s2[100];
    printf("Enter the first string: ");
    gets(s1);
    printf("Enter the second string: ");
    gets(s2);

    // Calculate the Levenshtein distance
    int distance = levenshtein(s1, s2);

    // Print the distance
    printf("The Levenshtein distance between '%s' and '%s' is %d.\n", s1, s2, distance);

    return 0;
}