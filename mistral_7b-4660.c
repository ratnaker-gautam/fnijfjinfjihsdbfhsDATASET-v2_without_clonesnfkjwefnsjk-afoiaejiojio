//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

void init_matrix(int matrix[MAX_SIZE][MAX_SIZE], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j <= i; j++) {
            matrix[i][j] = j;
        }
        matrix[i][i] = 0;
    }
}

int levenshtein_distance(const char *s1, const char *s2, int size) {
    int matrix[MAX_SIZE][MAX_SIZE];
    init_matrix(matrix, size);

    for (int i = 0; i < size && s1[i]; i++) {
        matrix[i + 1][0] = i + 1;
        for (int j = 0; j < size && s2[j]; j++) {
            if (tolower(s1[i]) == tolower(s2[j])) {
                matrix[i + 1][j + 1] = matrix[i][j];
            } else {
                matrix[i + 1][j + 1] = 1 + min(matrix[i + 1][j], matrix[i][j + 1], matrix[i][j]);
            }
        }
    }

    return matrix[size][size];
}

int min(int a, int b, int c) {
    int min = a;
    if (b < min) min = b;
    if (c < min) min = c;
    return min;
}

int main() {
    const char *s1 = "knight";
    const char *s2 = "night";

    int size = strlen(s1);

    printf("Levenshtein Distance between '%s' and '%s': %d\n", s1, s2, levenshtein_distance(s1, s2, size));

    return 0;
}