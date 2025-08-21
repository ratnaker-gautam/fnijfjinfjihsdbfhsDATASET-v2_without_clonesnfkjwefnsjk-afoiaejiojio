//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

void print_matrix(int **matrix, int len1, int len2) {
    int i, j;
    printf("\nLevenshtein Distance Matrix:\n");

    for (i = 0; i <= len1; i++) {
        printf("%2d ", i);
    }
    printf("|");

    for (j = 0; j <= len2; j++) {
        printf("%2d ", j);
    }
    printf("\n--");

    for (i = 0; i <= len1; i++) {
        printf("-");
        for (j = 0; j <= len2; j++) {
            printf("-%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int min(int a, int b, int c) {
    if (a <= b && a <= c)
        return a;
    if (b <= a && b <= c)
        return b;
    return c;
}

int levenshtein_distance(char *str1, char *str2, int len1, int len2) {
    int **matrix;
    int i, j;

    matrix = (int **)calloc((len1 + 1), sizeof(int *));
    for (i = 0; i <= len1; i++) {
        matrix[i] = (int *)calloc((len2 + 1), sizeof(int));
    }

    for (i = 0; i <= len1; i++) {
        matrix[i][0] = i;
    }

    for (j = 0; j <= len2; j++) {
        matrix[0][j] = j;
    }

    for (i = 1; i <= len1; i++) {
        for (j = 1; j <= len2; j++) {
            if (str1[i - 1] == str2[j - 1]) {
                matrix[i][j] = matrix[i - 1][j - 1];
            } else {
                matrix[i][j] = 1 + min(matrix[i - 1][j], matrix[i][j - 1], matrix[i - 1][j - 1]);
            }
        }
    }

    free_matrix(matrix, len1 + 1);

    return matrix[len1][len2];
}

void free_matrix(int **matrix, int size) {
    int i;
    for (i = 0; i < size; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

int main() {
    char str1[MAX_LENGTH], str2[MAX_LENGTH];
    int len1, len2;

    printf("Enter the first string: ");
    scanf("%s", str1);
    len1 = strlen(str1);

    printf("Enter the second string: ");
    scanf("%s", str2);
    len2 = strlen(str2);

    if (len1 > MAX_LENGTH || len2 > MAX_LENGTH) {
        printf("Error: String length exceeds the maximum limit.\n");
        return 1;
    }

    int distance = levenshtein_distance(str1, str2, len1, len2);

    printf("The Levenshtein Distance between '%s' and '%s' is: %d\n", str1, str2, distance);

    return 0;
}