//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// An optimized Levenshtein distance calculator with matrix memoization.
int levenshtein(const char *s1, const char *s2) {
    // Initialize the memoization matrix.
    int m = strlen(s1) + 1;
    int n = strlen(s2) + 1;
    int matrix[m][n];
    for (int i = 0; i < m; i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j < n; j++) {
        matrix[0][j] = j;
    }

    // Calculate the Levenshtein distance using memoization.
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
            matrix[i][j] =
                fmin(matrix[i - 1][j] + 1, // Deletion
                     fmin(matrix[i][j - 1] + 1, // Insertion
                          matrix[i - 1][j - 1] + cost)); // Substitution
        }
    }

    // Return the Levenshtein distance.
    return matrix[m - 1][n - 1];
}

// A wrapper function to compute the Levenshtein distance between two strings.
int compute_distance(const char *s1, const char *s2) {
    if (s1 == NULL || s2 == NULL) {
        return -1;
    }

    if (strlen(s1) == 0 || strlen(s2) == 0) {
        return strlen(s1) + strlen(s2);
    }

    // Compute and return the Levenshtein distance.
    return levenshtein(s1, s2);
}

int main() {
    // Test the Levenshtein distance calculator.
    char *s1 = "Hello";
    char *s2 = "World";
    int distance = compute_distance(s1, s2);

    // Print the result.
    printf("The Levenshtein distance between '%s' and '%s' is %d.\n", s1, s2, distance);
    return 0;
}