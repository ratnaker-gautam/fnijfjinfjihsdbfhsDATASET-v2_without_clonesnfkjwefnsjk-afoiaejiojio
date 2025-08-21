//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

int min(int x, int y, int z) {
    if (x <= y && x <= z)
        return x;
    else if (y <= x && y <= z)
        return y;
    else
        return z;
}

int levenshtein_distance(char *str1, char *str2, int len1, int len2) {
    int matrix[len1 + 1][len2 + 1];

    int i, j, cost;

    for (i = 0; i <= len1; i++) {
        for (j = 0; j <= len2; j++) {
            if (i == 0)
                matrix[i][j] = j;

            if (j == 0)
                matrix[i][j] = i;

            if (str1[i - 1] == str2[j - 1]) {
                cost = 0;
            } else {
                cost = 1;
            }

            matrix[i][j] = min(matrix[i - 1][j] + 1, matrix[i][j - 1] + 1, matrix[i - 1][j - 1] + cost);
        }
    }

    return matrix[len1][len2];
}

int main() {
    char str1[MAX_LEN], str2[MAX_LEN];
    int len1, len2;

    printf("Enter first string: ");
    fgets(str1, sizeof(str1), stdin);
    len1 = strlen(str1);
    str1[len1 - 1] = '\0';

    printf("Enter second string: ");
    fgets(str2, sizeof(str2), stdin);
    len2 = strlen(str2);
    str2[len2 - 1] = '\0';

    printf("Levenshtein Distance between '%s' and '%s': %d\n", str1, str2, levenshtein_distance(str1, str2, len1, len2));

    return 0;
}