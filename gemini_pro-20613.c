//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: optimized
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Optimized C Levenshtein Distance Calculator

// Levenshtein distance between two strings
int levenshtein(const char *s1, const char *s2) {
    const size_t len1 = strlen(s1);
    const size_t len2 = strlen(s2);

    // Base cases: empty strings
    if (len1 == 0) return len2;
    if (len2 == 0) return len1;

    // Create a matrix to store the distances
    int matrix[len1 + 1][len2 + 1];

    // Initialize the first row and column
    for (int i = 0; i <= len1; i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= len2; j++) {
        matrix[0][j] = j;
    }

    // Compute the distances
    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                matrix[i][j] = matrix[i - 1][j - 1];
            } else {
                int min = matrix[i - 1][j - 1];
                if (matrix[i - 1][j] < min) min = matrix[i - 1][j];
                if (matrix[i][j - 1] < min) min = matrix[i][j - 1];
                matrix[i][j] = min + 1;
            }
        }
    }

    // Return the distance
    return matrix[len1][len2];
}

int main() {
    // Test the function
    const char *s1 = "kitten";
    const char *s2 = "sitting";
    printf("Levenshtein distance between \"%s\" and \"%s\": %d\n", s1, s2, levenshtein(s1, s2));

    return 0;
}