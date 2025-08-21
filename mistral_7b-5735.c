//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 100

int min(int a, int b, int c) {
    if (a <= b && a <= c)
        return a;
    if (b <= a && b <= c)
        return b;
    return c;
}

int levenshtein_distance(const char *str1, const char *str2, int len1, int len2) {
    int matrix[MAX_STRING_LENGTH][MAX_STRING_LENGTH];

    // Initialize first row and column
    for (int i = 0; i <= len1; i++) {
        matrix[i][0] = i;
    }

    for (int j = 0; j <= len2; j++) {
        matrix[0][j] = j;
    }

    // Fill in the rest of the matrix
    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            char char1 = str1[i - 1];
            char char2 = str2[j - 1];

            int cost = (char1 == char2) ? 0 : 1;

            matrix[i][j] = min(matrix[i - 1][j] + 1, matrix[i][j - 1] + 1, matrix[i - 1][j - 1] + cost);
        }
    }

    return matrix[len1][len2];
}

int main() {
    char str1[MAX_STRING_LENGTH] = "";
    char str2[MAX_STRING_LENGTH] = "";

    printf("Enter first string: ");
    fgets(str1, sizeof(str1), stdin);
    str1[strcspn(str1, "\n")] = '\0';

    printf("Enter second string: ");
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = '\0';

    int len1 = strlen(str1);
    int len2 = strlen(str2);

    if (len1 > MAX_STRING_LENGTH || len2 > MAX_STRING_LENGTH) {
        printf("Error: Input strings too long.\n");
        return 1;
    }

    int distance = levenshtein_distance(str1, str2, len1, len2);
    printf("Levenshtein distance between '%s' and '%s': %d\n", str1, str2, distance);

    return 0;
}