//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of the strings to be compared
#define MAX_STR_LEN 100

// Define the cost of insertion, deletion, and substitution operations
#define COST_INSERT 1
#define COST_DELETE 1
#define COST_SUBSTITUTE 1

// Function to calculate the Levenshtein distance between two strings
int levenshtein_distance(char *str1, char *str2) {
    // Get the lengths of the strings
    int len1 = strlen(str1);
    int len2 = strlen(str2);

    // Create a matrix to store the Levenshtein distances
    int matrix[len1 + 1][len2 + 1];

    // Initialize the first row and column of the matrix
    for (int i = 0; i <= len1; i++) {
        matrix[i][0] = i * COST_DELETE;
    }
    for (int j = 0; j <= len2; j++) {
        matrix[0][j] = j * COST_INSERT;
    }

    // Calculate the Levenshtein distances
    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            if (str1[i - 1] == str2[j - 1]) {
                matrix[i][j] = matrix[i - 1][j - 1];
            } else {
                matrix[i][j] = fmin(fmin(matrix[i - 1][j] + COST_DELETE, matrix[i][j - 1] + COST_INSERT), matrix[i - 1][j - 1] + COST_SUBSTITUTE);
            }
        }
    }

    // Return the Levenshtein distance
    return matrix[len1][len2];
}

// Function to test the Levenshtein distance calculator
int main() {
    // Initialize the string variables
    char str1[] = "kitten";
    char str2[] = "sitting";

    // Calculate the Levenshtein distance
    int distance = levenshtein_distance(str1, str2);

    // Print the result
    printf("The Levenshtein distance between \"%s\" and \"%s\" is %d\n", str1, str2, distance);

    return 0;
}