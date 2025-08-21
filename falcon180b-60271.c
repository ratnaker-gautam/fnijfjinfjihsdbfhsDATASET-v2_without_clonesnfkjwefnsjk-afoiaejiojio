//Falcon-180B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int levenshtein_distance(char* str1, char* str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int matrix[MAX_LENGTH][MAX_LENGTH];
    int i, j;

    // Initialize the matrix with zeros
    for (i = 0; i <= len1; i++) {
        for (j = 0; j <= len2; j++) {
            matrix[i][j] = 0;
        }
    }

    // Fill the first row and column with increasing values
    for (i = 1; i <= len1; i++) {
        matrix[i][0] = i;
    }
    for (j = 1; j <= len2; j++) {
        matrix[0][j] = j;
    }

    // Fill the rest of the matrix
    for (i = 1; i <= len1; i++) {
        for (j = 1; j <= len2; j++) {
            if (str1[i-1] == str2[j-1]) {
                matrix[i][j] = matrix[i-1][j-1];
            } else {
                matrix[i][j] = matrix[i-1][j] + 1;
                matrix[i][j] = matrix[i][j-1] + 1;
                matrix[i][j] = matrix[i-1][j-1] + 1;
            }
        }
    }

    return matrix[len1][len2];
}

int main() {
    char* str1 = "kitten";
    char* str2 = "sitting";
    int distance = levenshtein_distance(str1, str2);

    printf("Levenshtein distance between '%s' and '%s': %d\n", str1, str2, distance);

    return 0;
}