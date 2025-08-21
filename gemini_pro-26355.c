//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: funny
#include <stdio.h>
#include <string.h>

// Calculating the Levenshtein Distance between two strings is like trying to turn a teddy bear into a real bear.
// You start with the teddy bear and start changing it a little bit at a time.
// But every time you make a change, you have to pay a cost.
// The cost depends on the type of change you make.

// The types of changes are:
// 1. Insert a character
// 2. Delete a character
// 3. Replace a character

// The cost of each type of change is different.
// The cost of inserting a character is 1.
// The cost of deleting a character is 1.
// The cost of replacing a character is 2.

// The Levenshtein Distance between two strings is the minimum total cost of the changes needed to turn one string into the other.

// For example, the Levenshtein Distance between the strings "kitten" and "sitting" is 3.
// The changes needed to turn "kitten" into "sitting" are:
// 1. Replace 'k' with 's'
// 2. Insert 'i'
// 3. Insert 't'

// The total cost of these changes is 3.

// Here is a function that calculates the Levenshtein Distance between two strings:

int levenshtein_distance(char *s1, char *s2) {
    // Create a matrix to store the costs of the changes needed to turn s1 into s2.
    int matrix[strlen(s1) + 1][strlen(s2) + 1];

    // Initialize the first row and column of the matrix with the costs of inserting or deleting characters.
    for (int i = 0; i <= strlen(s1); i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= strlen(s2); j++) {
        matrix[0][j] = j;
    }

    // Calculate the costs of the changes needed to turn s1 into s2.
    for (int i = 1; i <= strlen(s1); i++) {
        for (int j = 1; j <= strlen(s2); j++) {
            if (s1[i - 1] == s2[j - 1]) {
                // If the characters at the current positions in s1 and s2 are the same, then the cost of the change is 0.
                matrix[i][j] = matrix[i - 1][j - 1];
            } else {
                // If the characters at the current positions in s1 and s2 are not the same, then the cost of the change is the minimum of the costs of the following changes:
                // 1. Inserting a character
                // 2. Deleting a character
                // 3. Replacing a character
                matrix[i][j] = 1 + fmin(matrix[i - 1][j], fmin(matrix[i][j - 1], matrix[i - 1][j - 1]));
            }
        }
    }

    // Return the cost of the change that has the minimum total cost.
    return matrix[strlen(s1)][strlen(s2)];
}

int main() {
    // Ask the user to input two strings.
    char s1[100], s2[100];
    printf("Enter two strings: ");
    scanf("%s %s", s1, s2);

    // Calculate the Levenshtein Distance between the two strings.
    int distance = levenshtein_distance(s1, s2);

    // Print the Levenshtein Distance.
    printf("The Levenshtein Distance between %s and %s is %d.\n", s1, s2, distance);

    return 0;
}