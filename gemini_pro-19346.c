//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the Levenshtein distance between two strings
int levenshtein(char *s1, char *s2)
{
    // Get the lengths of the strings
    int len1 = strlen(s1);
    int len2 = strlen(s2);

    // Create a matrix to store the Levenshtein distances
    int matrix[len1 + 1][len2 + 1];

    // Initialize the first row and column of the matrix
    for (int i = 0; i <= len1; i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= len2; j++) {
        matrix[0][j] = j;
    }

    // Calculate the Levenshtein distances for the rest of the matrix
    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
            matrix[i][j] = min(matrix[i - 1][j] + 1,  // Deletion
                                matrix[i][j - 1] + 1,  // Insertion
                                matrix[i - 1][j - 1] + cost); // Substitution
        }
    }

    // Return the Levenshtein distance
    return matrix[len1][len2];
}

// Function to find the minimum of three integers
int min(int a, int b, int c)
{
    return a < b ? (a < c ? a : c) : (b < c ? b : c);
}

// Function to test the Levenshtein distance calculator
int main()
{
    // Define two strings
    char *s1 = "kitten";
    char *s2 = "sitting";

    // Calculate the Levenshtein distance between the two strings
    int distance = levenshtein(s1, s2);

    // Print the Levenshtein distance
    printf("The Levenshtein distance between \"%s\" and \"%s\" is %d\n", s1, s2, distance);

    return 0;
}