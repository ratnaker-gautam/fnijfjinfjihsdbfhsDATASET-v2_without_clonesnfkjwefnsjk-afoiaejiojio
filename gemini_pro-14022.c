//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// This function calculates the Levenshtein distance between two strings.
int levenshtein(const char *s1, const char *s2) {
    // Get the lengths of the strings.
    size_t len1 = strlen(s1);
    size_t len2 = strlen(s2);

    // Create a matrix to store the Levenshtein distances.
    int matrix[len1 + 1][len2 + 1];

    // Initialize the first row and column of the matrix.
    for (size_t i = 0; i <= len1; i++) {
        matrix[i][0] = i;
    }
    for (size_t j = 0; j <= len2; j++) {
        matrix[0][j] = j;
    }

    // Calculate the Levenshtein distances.
    for (size_t i = 1; i <= len1; i++) {
        for (size_t j = 1; j <= len2; j++) {
            int cost = s1[i - 1] == s2[j - 1] ? 0 : 1;
            matrix[i][j] = min(
                matrix[i - 1][j] + 1, // Deletion
                matrix[i][j - 1] + 1, // Insertion
                matrix[i - 1][j - 1] + cost // Substitution
            );
        }
    }

    // Return the Levenshtein distance.
    return matrix[len1][len2];
}

// This function finds the minimum of three integers.
int min(int a, int b, int c) {
    return a < b ? (a < c ? a : c) : (b < c ? b : c);
}

// This is the main function.
int main(void) {
    // Get the two strings from the user.
    char s1[100];
    char s2[100];
    printf("Enter the first string: ");
    fgets(s1, 100, stdin);
    printf("Enter the second string: ");
    fgets(s2, 100, stdin);

    // Calculate the Levenshtein distance.
    int distance = levenshtein(s1, s2);

    // Print the Levenshtein distance.
    printf("The Levenshtein distance is: %d\n", distance);

    return 0;
}