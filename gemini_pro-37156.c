//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: imaginative
#include <stdio.h>
#include <string.h>

// The kingdom of Levenshtein is a magical land where words can be transformed into each other.
// The distance between two words is the minimum number of edits (insertions, deletions, or substitutions) required to change one word into the other.
// The brave knight Levenshtein has devised a formula to calculate this distance, and he has generously shared it with the world.
// This program uses the Levenshtein distance to compare two words and find the minimum number of edits required to transform one into the other.

// The Levenshtein distance is a matrix of distances between the characters of two words.
// The first row and column of the matrix are initialized to 0, since the distance between a word and itself is always 0.
// The rest of the matrix is filled in using the following formula:
//
// D(i, j) = min(
//   D(i-1, j) + 1, // Cost of inserting a character
//   D(i, j-1) + 1, // Cost of deleting a character
//   D(i-1, j-1) + (a[i] != b[j]) // Cost of substituting a character
// )

int levenshtein(char *a, char *b) {
    int len_a = strlen(a);
    int len_b = strlen(b);
    int matrix[len_a + 1][len_b + 1];

    // Initialize the first row and column of the matrix to 0.
    for (int i = 0; i <= len_a; i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= len_b; j++) {
        matrix[0][j] = j;
    }

    // Fill in the rest of the matrix using the Levenshtein distance formula.
    for (int i = 1; i <= len_a; i++) {
        for (int j = 1; j <= len_b; j++) {
            int cost_insert = matrix[i-1][j] + 1;
            int cost_delete = matrix[i][j-1] + 1;
            int cost_substitute = matrix[i-1][j-1] + (a[i-1] != b[j-1]);
            matrix[i][j] = fmin(cost_insert, fmin(cost_delete, cost_substitute));
        }
    }

    // Return the distance between the two words.
    return matrix[len_a][len_b];
}

int main() {
    char a[] = "kitten";
    char b[] = "sitting";

    int distance = levenshtein(a, b);

    printf("The Levenshtein distance between \"%s\" and \"%s\" is %d.\n", a, b, distance);

    return 0;
}