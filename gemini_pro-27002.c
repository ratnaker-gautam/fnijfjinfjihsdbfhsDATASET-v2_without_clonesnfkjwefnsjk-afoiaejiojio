//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A peace-loving function to calculate the Levenshtein distance between two strings.
// The goal is to make the journey from one string to another as harmonious and forgiving as possible.
int levenshtein_distance(const char *s1, const char *s2) {
    // Check for null strings.
    if (s1 == NULL || s2 == NULL) {
        return -1;  // Return an error code to signal an invalid input.
    }

    // Get the lengths of the strings.
    size_t len1 = strlen(s1);
    size_t len2 = strlen(s2);

    // Create a matrix to store the distances.
    int matrix[len1 + 1][len2 + 1];

    // Initialize the first row and column of the matrix.
    for (int i = 0; i <= len1; i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= len2; j++) {
        matrix[0][j] = j;
    }

    // Fill in the rest of the matrix.
    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;  // Cost of substitution.
            matrix[i][j] = min(matrix[i - 1][j] + 1,  // Cost of insertion.
                               matrix[i][j - 1] + 1,  // Cost of deletion.
                               matrix[i - 1][j - 1] + cost);  // Cost of substitution.
        }
    }

    // Return the distance from the last cell of the matrix.
    return matrix[len1][len2];
}

// A helper function to find the minimum of three integers.
int min(int a, int b, int c) {
    return a < b ? (a < c ? a : c) : (b < c ? b : c);
}

// A test function to demonstrate the Levenshtein distance calculator.
int main() {
    // Define two strings.
    char *s1 = "kitten";
    char *s2 = "sitting";

    // Calculate the Levenshtein distance between the strings.
    int distance = levenshtein_distance(s1, s2);

    // Print the result.
    printf("The Levenshtein distance between \"%s\" and \"%s\" is %d.\n", s1, s2, distance);

    return 0;
}