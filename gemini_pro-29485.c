//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: calm
#include <stdio.h>
#include <string.h>

// Calculate the Levenshtein distance between two strings
int levenshtein(const char *s1, const char *s2) {
    // Create a matrix to store the distances
    int matrix[strlen(s1) + 1][strlen(s2) + 1];

    // Initialize the first row and column of the matrix
    for (int i = 0; i <= strlen(s1); i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= strlen(s2); j++) {
        matrix[0][j] = j;
    }

    // Calculate the distances
    for (int i = 1; i <= strlen(s1); i++) {
        for (int j = 1; j <= strlen(s2); j++) {
            if (s1[i - 1] == s2[j - 1]) {
                matrix[i][j] = matrix[i - 1][j - 1];
            } else {
                matrix[i][j] = fmin(matrix[i - 1][j - 1], fmin(matrix[i][j - 1], matrix[i - 1][j])) + 1;
            }
        }
    }

    // Return the distance
    return matrix[strlen(s1)][strlen(s2)];
}

// Print the Levenshtein distance between two strings
void print_levenshtein(const char *s1, const char *s2) {
    printf("The Levenshtein distance between '%s' and '%s' is %d\n", s1, s2, levenshtein(s1, s2));
}

// Main function
int main() {
    // Test the Levenshtein distance calculator
    print_levenshtein("hello", "world");  // 4
    print_levenshtein("kitten", "sitting");  // 3
    print_levenshtein("book", "back");  // 2
    print_levenshtein("house", "horse");  // 3
    print_levenshtein("spring", "string");  // 1
    print_levenshtein("apple", "banana");  // 3
    print_levenshtein("car", "bike");  // 3
    print_levenshtein("computer", "calculator");  // 7
    print_levenshtein("dog", "frog");  // 3
    print_levenshtein("elephant", "giraffe");  // 6

    return 0;
}