//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the Levenshtein distance between two strings
int levenshtein(const char *s1, const char *s2) {
    // Create a matrix to store the distances
    int m[strlen(s1) + 1][strlen(s2) + 1];

    // Initialize the first row and column of the matrix
    for (int i = 0; i <= strlen(s1); i++) {
        m[i][0] = i;
    }
    for (int j = 0; j <= strlen(s2); j++) {
        m[0][j] = j;
    }

    // Calculate the distances
    for (int i = 1; i <= strlen(s1); i++) {
        for (int j = 1; j <= strlen(s2); j++) {
            int cost = s1[i - 1] == s2[j - 1] ? 0 : 1;
            m[i][j] = min(min(m[i - 1][j] + 1, m[i][j - 1] + 1), m[i - 1][j - 1] + cost);
        }
    }

    // Return the distance
    return m[strlen(s1)][strlen(s2)];
}

// Function to find the minimum of three integers
int min(int a, int b, int c) {
    return a < b ? (a < c ? a : c) : (b < c ? b : c);
}

// Main function
int main() {
    // Get the input strings
    char s1[100], s2[100];
    printf("Enter the first string: ");
    gets(s1);
    printf("Enter the second string: ");
    gets(s2);

    // Calculate the Levenshtein distance
    int distance = levenshtein(s1, s2);

    // Print the distance
    printf("The Levenshtein distance between \"%s\" and \"%s\" is %d\n", s1, s2, distance);

    return 0;
}