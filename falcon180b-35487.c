//Falcon-180B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LENGTH 1000

// Function to calculate the Levenshtein Distance
int levenshtein_distance(char* str1, char* str2, int len1, int len2) {
    int matrix[MAX_LENGTH][MAX_LENGTH];
    int i, j;
    int cost;

    // Initialize the matrix with increasing costs
    for (i = 0; i <= len1; i++) {
        matrix[i][0] = i;
    }
    for (j = 0; j <= len2; j++) {
        matrix[0][j] = j;
    }

    // Fill in the matrix
    for (i = 1; i <= len1; i++) {
        for (j = 1; j <= len2; j++) {
            cost = (str1[i - 1] == str2[j - 1])? 0 : 1;
            matrix[i][j] = matrix[i - 1][j] + 1;
            matrix[i][j] = (matrix[i][j - 1] < matrix[i][j])? matrix[i][j - 1] : matrix[i][j];
            matrix[i][j] = (matrix[i - 1][j - 1] + cost < matrix[i][j])? matrix[i - 1][j - 1] + cost : matrix[i][j];
        }
    }

    return matrix[len1][len2];
}

int main() {
    char str1[MAX_LENGTH];
    char str2[MAX_LENGTH];
    int len1, len2;

    printf("Enter the first string: ");
    fgets(str1, MAX_LENGTH, stdin);
    len1 = strlen(str1);

    printf("Enter the second string: ");
    fgets(str2, MAX_LENGTH, stdin);
    len2 = strlen(str2);

    int distance = levenshtein_distance(str1, str2, len1, len2);

    printf("Levenshtein Distance: %d\n", distance);

    return 0;
}