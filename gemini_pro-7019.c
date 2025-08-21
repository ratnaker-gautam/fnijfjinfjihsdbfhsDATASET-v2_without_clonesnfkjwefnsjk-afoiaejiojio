//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Calculate the Levenshtein distance between two strings
int levenshtein(char *s, char *t) {
    // Create a matrix to store the distances
    int m[strlen(s) + 1][strlen(t) + 1];

    // Initialize the first row and column of the matrix
    for (int i = 0; i <= strlen(s); i++) {
        m[i][0] = i;
    }
    for (int j = 0; j <= strlen(t); j++) {
        m[0][j] = j;
    }

    // Calculate the distances for the rest of the matrix
    for (int i = 1; i <= strlen(s); i++) {
        for (int j = 1; j <= strlen(t); j++) {
            if (s[i - 1] == t[j - 1]) {
                m[i][j] = m[i - 1][j - 1];
            }
            else {
                m[i][j] = 1 + minimum(m[i - 1][j],
                                       m[i][j - 1],
                                       m[i - 1][j - 1]);
            }
        }
    }

    // Return the distance between the two strings
    return m[strlen(s)][strlen(t)];
}

// Find the minimum of three integers
int minimum(int a, int b, int c) {
    int min = a;
    if (b < min) {
        min = b;
    }
    if (c < min) {
        min = c;
    }
    return min;
}

// Print a usage message and exit
void usage(void) {
    fprintf(stderr, "Usage: levenshtein s t\n");
    fprintf(stderr, "Calculates the Levenshtein distance between two strings.\n");
    exit(1);
}

// Main function
int main(int argc, char *argv[]) {
    // Check the number of arguments
    if (argc != 3) {
        usage();
    }

    // Calculate the Levenshtein distance
    int distance = levenshtein(argv[1], argv[2]);

    // Print the distance
    printf("The Levenshtein distance between %s and %s is %d.\n", argv[1], argv[2], distance);

    return 0;
}