//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct cell {
    size_t cost;
    char prev;
    struct cell* down;
} cell;

size_t levenshtein_distance(char* str1, char* str2, size_t len1, size_t len2) {
    size_t i, j, cost;
    cell** matrix;

    if (!str1 || !str2) return len1 + len2;

    matrix = calloc((len1 + 1) * (len2 + 1), sizeof(cell*));
    for (i = 0; i <= len1; i++) {
        matrix[i] = calloc(len2 + 1, sizeof(cell));

        if (i) matrix[i][0].cost = i;
    }
    for (j = 0; j <= len2; j++) {
        matrix[0][j].cost = j;
    }

    for (i = 1; i <= len1; i++) {
        for (j = 1; j <= len2; j++) {
            cost = (str1[i - 1] == str2[j - 1]) ? 0 : 1;

            matrix[i][j].cost = 1 + (
                (matrix[i - 1][j].cost < matrix[i][j - 1].cost) ? (
                    matrix[i - 1][j].cost
                ) : (
                    matrix[i][j - 1].cost
                )
            );
            matrix[i][j].prev = (cost > matrix[i - 1][j].cost) ? (
                str1[i - 1]
            ) : (
                str2[j - 1]
            );
            matrix[i][j].down = matrix[i - 1];
        }
    }

    i = len1;
    j = len2;

    while (i && j) {
        if (matrix[i][j].cost > matrix[i - 1][j].cost) {
            i--;
            putchar(matrix[i][j].prev);
        } else {
            j--;
            putchar(matrix[i][j].prev);
        }
    }

    free_matrix(matrix);

    return matrix[len1][len2].cost;
}

void free_matrix(cell** matrix) {
    size_t i;
    for (i = 0; i <= sizeof(matrix) / sizeof(cell*); i++) {
        if (matrix[i]) free(matrix[i]);
    }
    free(matrix);
}

int main(void) {
    char* str1 = "The quick brown fox jumps over the lazy dog";
    char* str2 = "A quick brown fox jumps over a lazy dog.";

    size_t len1 = strlen(str1);
    size_t len2 = strlen(str2);

    printf("Levenshtein Distance: %zu\n", levenshtein_distance(str1, str2, len1, len2));

    free(str1);
    free(str2);

    return EXIT_SUCCESS;
}