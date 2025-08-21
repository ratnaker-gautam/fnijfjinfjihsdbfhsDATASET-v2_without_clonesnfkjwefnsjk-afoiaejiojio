//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

int min(int a, int b, int c) {
    return (a < b ? (a < c ? a : c) : (b < c ? b : c));
}

int levenshtein_distance(char *str1, char *str2, int length1, int length2) {
    int matrix[length1 + 1][length2 + 1];

    int i, j;

    // Initialize matrix with infinite distance for first column
    for (i = 0; i <= length1; i++) {
        matrix[i][0] = i;
    }

    // Initialize matrix with infinite distance for first row
    for (j = 0; j <= length2; j++) {
        matrix[0][j] = j;
    }

    // Initialize matrix with zero for first cell
    matrix[0][0] = 0;

    // Calculate Levenshtein distance
    for (i = 1; i <= length1; i++) {
        for (j = 1; j <= length2; j++) {
            int cost = (str1[i - 1] == str2[j - 1] ? 0 : 1);

            matrix[i][j] = min(matrix[i - 1][j] + 1,     // deletion
                              matrix[i][j - 1] + 1,    // insertion
                              matrix[i - 1][j - 1] + cost // substitution
                             );
        }
    }

    return matrix[length1][length2];
}

int main() {
    char str1[MAX_WORD_LENGTH], str2[MAX_WORD_LENGTH];
    int length1, length2;

    printf("Enter first word: ");
    fgets(str1, MAX_WORD_LENGTH, stdin);
    str1[strcspn(str1, "\n")] = '\0';
    length1 = strlen(str1);

    printf("Enter second word: ");
    fgets(str2, MAX_WORD_LENGTH, stdin);
    str2[strcspn(str2, "\n")] = '\0';
    length2 = strlen(str2);

    int distance = levenshtein_distance(str1, str2, length1, length2);

    printf("Levenshtein Distance: %d\n", distance);

    return 0;
}