//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

int min(int a, int b, int c) {
    return (a < b ? (a < c ? a : c) : (b < c ? b : c));
}

int calculateLevenshteinDistance(char *str1, char *str2, int m, int n) {
    int matrix[MAX_SIZE][MAX_SIZE];

    for (int i = 0; i <= m; i++) {
        matrix[i][0] = i;
    }

    for (int j = 0; j <= n; j++) {
        matrix[0][j] = j;
    }

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            int cost = (str1[i - 1] == str2[j - 1] ? 0 : 1);
            matrix[i][j] = min(matrix[i - 1][j] + 1, matrix[i][j - 1] + 1, matrix[i - 1][j - 1] + cost);
        }
    }

    return matrix[m][n];
}

int main() {
    char str1[MAX_SIZE];
    char str2[MAX_SIZE];
    int m, n;

    printf("Enter first string: ");
    fgets(str1, sizeof(str1), stdin);
    str1[strcspn(str1, "\n")] = '\0';
    m = strlen(str1);

    printf("Enter second string: ");
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = '\0';
    n = strlen(str2);

    if (m > MAX_SIZE || n > MAX_SIZE) {
        printf("Error: String size exceeds maximum limit.\n");
        return 1;
    }

    int distance = calculateLevenshteinDistance(str1, str2, m, n);
    printf("Levenshtein Distance: %d\n", distance);

    return 0;
}