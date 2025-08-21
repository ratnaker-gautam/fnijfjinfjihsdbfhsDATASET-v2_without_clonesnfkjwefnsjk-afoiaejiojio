//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Compute the Levenshtein distance between two strings.
int levenshtein(const char *s1, const char *s2) {
    // Create a matrix to store the Levenshtein distances.
    int matrix[strlen(s1) + 1][strlen(s2) + 1];

    // Initialize the first row and column of the matrix.
    for (int i = 0; i <= strlen(s1); i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= strlen(s2); j++) {
        matrix[0][j] = j;
    }

    // Compute the Levenshtein distances for the remaining cells in the matrix.
    for (int i = 1; i <= strlen(s1); i++) {
        for (int j = 1; j <= strlen(s2); j++) {
            if (s1[i - 1] == s2[j - 1]) {
                matrix[i][j] = matrix[i - 1][j - 1];
            } else {
                matrix[i][j] = fmin(fmin(matrix[i - 1][j], matrix[i][j - 1]), matrix[i - 1][j - 1]) + 1;
            }
        }
    }

    // Return the Levenshtein distance.
    return matrix[strlen(s1)][strlen(s2)];
}

// Print a usage message and exit the program.
void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s string1 string2\n", argv0);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    // Check the number of arguments.
    if (argc != 3) {
        usage(argv[0]);
    }

    // Compute the Levenshtein distance between the two strings.
    int distance = levenshtein(argv[1], argv[2]);

    // Print the Levenshtein distance.
    printf("The Levenshtein distance between \"%s\" and \"%s\" is %d.\n", argv[1], argv[2], distance);

    return 0;
}