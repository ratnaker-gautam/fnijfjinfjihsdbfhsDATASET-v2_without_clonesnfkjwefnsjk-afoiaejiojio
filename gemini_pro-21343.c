//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the Levenshtein distance between two strings
int levenshtein(char *s1, char *s2) {
    // Create a matrix to store the Levenshtein distances
    int m[strlen(s1) + 1][strlen(s2) + 1];

    // Initialize the first row and column of the matrix
    for (int i = 0; i <= strlen(s1); i++) {
        m[i][0] = i;
    }
    for (int j = 0; j <= strlen(s2); j++) {
        m[0][j] = j;
    }

    // Fill in the rest of the matrix
    for (int i = 1; i <= strlen(s1); i++) {
        for (int j = 1; j <= strlen(s2); j++) {
            if (s1[i - 1] == s2[j - 1]) {
                m[i][j] = m[i - 1][j - 1];
            } else {
                m[i][j] = 1 + min(m[i - 1][j], min(m[i][j - 1], m[i - 1][j - 1]));
            }
        }
    }

    // Return the Levenshtein distance
    return m[strlen(s1)][strlen(s2)];
}

// Function to find the minimum of three integers
int min(int a, int b, int c) {
    if (a < b) {
        return a < c ? a : c;
    } else {
        return b < c ? b : c;
    }
}

// Main function
int main() {
    // Get the two strings from the user
    char s1[100], s2[100];
    printf("Enter the first string: ");
    scanf("%s", s1);
    printf("Enter the second string: ");
    scanf("%s", s2);

    // Calculate the Levenshtein distance between the two strings
    int distance = levenshtein(s1, s2);

    // Print the Levenshtein distance
    printf("The Levenshtein distance between the two strings is: %d\n", distance);

    return 0;
}