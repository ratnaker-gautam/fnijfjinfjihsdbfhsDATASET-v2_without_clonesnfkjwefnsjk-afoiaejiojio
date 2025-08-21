//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Calculate the Levenshtein distance between two strings
int levenshtein(char *str1, char *str2) {
    // Create a matrix to store the Levenshtein distances
    int matrix[strlen(str1) + 1][strlen(str2) + 1];

    // Initialize the first row and column of the matrix
    for (int i = 0; i <= strlen(str1); i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= strlen(str2); j++) {
        matrix[0][j] = j;
    }

    // Calculate the Levenshtein distances
    for (int i = 1; i <= strlen(str1); i++) {
        for (int j = 1; j <= strlen(str2); j++) {
            if (str1[i - 1] == str2[j - 1]) {
                matrix[i][j] = matrix[i - 1][j - 1];
            } else {
                matrix[i][j] = 1 + fmin(fmin(matrix[i - 1][j], matrix[i][j - 1]), matrix[i - 1][j - 1]);
            }
        }
    }

    // Return the Levenshtein distance
    return matrix[strlen(str1)][strlen(str2)];
}

// Print a usage message and exit
void usage(char *program_name) {
    printf("Usage: %s <str1> <str2>\n", program_name);
    printf("Calculate the Levenshtein distance between two strings.\n");
    exit(1);
}

// Main function
int main(int argc, char *argv[]) {
    // Check the number of arguments
    if (argc != 3) {
        usage(argv[0]);
    }

    // Get the two strings
    char *str1 = argv[1];
    char *str2 = argv[2];

    // Calculate the Levenshtein distance
    int distance = levenshtein(str1, str2);

    // Print the Levenshtein distance
    printf("The Levenshtein distance between \"%s\" and \"%s\" is %d.\n", str1, str2, distance);

    return 0;
}