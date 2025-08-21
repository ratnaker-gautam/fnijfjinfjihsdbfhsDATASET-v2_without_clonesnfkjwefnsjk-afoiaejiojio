//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: relaxed
#include <stdio.h>
#include <string.h>

// Calculate the Levenshtein distance between two strings
int levenshtein(const char *s1, const char *s2) {
    // Create a matrix to store the Levenshtein distances
    int matrix[strlen(s1) + 1][strlen(s2) + 1];

    // Initialize the first row and column of the matrix
    for (int i = 0; i <= strlen(s1); i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= strlen(s2); j++) {
        matrix[0][j] = j;
    }

    // Calculate the Levenshtein distances
    for (int i = 1; i <= strlen(s1); i++) {
        for (int j = 1; j <= strlen(s2); j++) {
            int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
            matrix[i][j] = min(
                matrix[i - 1][j] + 1, // Deletion
                matrix[i][j - 1] + 1, // Insertion
                matrix[i - 1][j - 1] + cost // Substitution
            );
        }
    }

    // Return the Levenshtein distance
    return matrix[strlen(s1)][strlen(s2)];
}

// Print the Levenshtein distance between two strings
void print_levenshtein(const char *s1, const char *s2) {
    printf("The Levenshtein distance between \"%s\" and \"%s\" is %d\n", s1, s2, levenshtein(s1, s2));
}

// Get the minimum of three integers
int min(int a, int b, int c) {
    return a < b ? (a < c ? a : c) : (b < c ? b : c);
}

// Main function
int main() {
    // Print the Levenshtein distances between some example strings
    print_levenshtein("kitten", "sitting");
    print_levenshtein("hello", "world");
    print_levenshtein("computer", "science");

    return 0;
}