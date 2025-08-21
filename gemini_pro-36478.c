//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: inquisitive
#include <stdio.h>
#include <string.h>

// Calculate the Levenshtein distance between two strings
int levenshtein(const char *s1, const char *s2) {
    // Get string lengths
    int n = strlen(s1);
    int m = strlen(s2);

    // Create matrix to store distances
    int matrix[n + 1][m + 1];

    // Initialize first row and column
    for (int i = 0; i <= n; i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= m; j++) {
        matrix[0][j] = j;
    }

    // Calculate distances
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
            matrix[i][j] = min(matrix[i - 1][j] + 1,  // Deletion
                                matrix[i][j - 1] + 1,  // Insertion
                                matrix[i - 1][j - 1] + cost);  // Substitution
        }
    }

    // Return distance
    return matrix[n][m];
}

// Find minimum of three integers
int min(int a, int b, int c) {
    if (a < b) {
        return (a < c) ? a : c;
    } else {
        return (b < c) ? b : c;
    }
}

// Test the function
int main() {
    char s1[] = "kitten";
    char s2[] = "sitting";

    // Calculate and print the distance
    int distance = levenshtein(s1, s2);
    printf("The Levenshtein distance between \"%s\" and \"%s\" is %d.\n", s1, s2, distance);

    return 0;
}