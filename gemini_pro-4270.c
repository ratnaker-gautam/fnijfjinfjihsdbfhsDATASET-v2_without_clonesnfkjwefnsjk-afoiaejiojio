//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Calculate the Levenshtein distance between two strings
int levenshteinDistance(const char *str1, const char *str2) {
    // Create a matrix to store the Levenshtein distances
    int ld[strlen(str1) + 1][strlen(str2) + 1];

    // Initialize the first row and column of the matrix
    for (int i = 0; i <= strlen(str1); i++) {
        ld[i][0] = i;
    }
    for (int j = 0; j <= strlen(str2); j++) {
        ld[0][j] = j;
    }

    // Calculate the Levenshtein distances
    for (int i = 1; i <= strlen(str1); i++) {
        for (int j = 1; j <= strlen(str2); j++) {
            ld[i][j] = fmin(fmin(ld[i - 1][j] + 1, ld[i][j - 1] + 1), ld[i - 1][j - 1] + (str1[i - 1] != str2[j - 1]));
        }
    }

    // Return the Levenshtein distance
    return ld[strlen(str1)][strlen(str2)];
}

// Print a usage message
void usage() {
    printf("Usage: levenshteinDistance <str1> <str2>\n");
    printf("Example: levenshteinDistance \"hello\" \"world\"\n");
}

// Main function
int main(int argc, char **argv) {
    // Check if the correct number of arguments is provided
    if (argc != 3) {
        usage();
        return 1;
    }

    // Get the two strings from the user
    const char *str1 = argv[1];
    const char *str2 = argv[2];

    // Calculate the Levenshtein distance between the two strings
    int distance = levenshteinDistance(str1, str2);

    // Print the Levenshtein distance
    printf("The Levenshtein distance between \"%s\" and \"%s\" is %d.\n", str1, str2, distance);

    return 0;
}