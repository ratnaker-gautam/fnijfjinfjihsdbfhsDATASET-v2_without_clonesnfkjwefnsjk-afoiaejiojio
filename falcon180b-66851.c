//Falcon-180B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int levenshtein_distance(char *str1, char *str2);

int main() {
    char str1[MAX_LENGTH], str2[MAX_LENGTH];

    printf("Enter first string: ");
    fgets(str1, MAX_LENGTH, stdin);
    printf("Enter second string: ");
    fgets(str2, MAX_LENGTH, stdin);

    int distance = levenshtein_distance(str1, str2);

    printf("Levenshtein distance between '%s' and '%s' is %d.\n", str1, str2, distance);

    return 0;
}

int levenshtein_distance(char *str1, char *str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int matrix[len1 + 1][len2 + 1];

    for (int i = 0; i <= len1; i++) {
        matrix[i][0] = i;
    }

    for (int j = 0; j <= len2; j++) {
        matrix[0][j] = j;
    }

    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            int cost;

            if (str1[i - 1] == str2[j - 1]) {
                cost = 0;
            } else {
                cost = 1;
            }

            matrix[i][j] = matrix[i - 1][j] + 1;

            if (matrix[i - 1][j] > matrix[i][j - 1]) {
                matrix[i][j] = matrix[i - 1][j] + 1;
            } else if (matrix[i - 1][j] < matrix[i][j - 1]) {
                matrix[i][j] = matrix[i][j - 1] + 1;
            }
        }
    }

    return matrix[len1][len2];
}