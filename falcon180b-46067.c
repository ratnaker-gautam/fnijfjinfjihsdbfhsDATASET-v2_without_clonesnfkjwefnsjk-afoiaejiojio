//Falcon-180B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LEN 100

typedef struct {
    char *str;
    int len;
} string_t;

int min(int a, int b) {
    return a < b? a : b;
}

void print_matrix(int **matrix, int len1, int len2) {
    for (int i = 0; i <= len1; i++) {
        for (int j = 0; j <= len2; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int levenshtein_distance(string_t *s1, string_t *s2) {
    int len1 = s1->len;
    int len2 = s2->len;
    int **matrix = malloc(sizeof(int *) * (len1 + 1));
    for (int i = 0; i <= len1; i++) {
        matrix[i] = malloc(sizeof(int) * (len2 + 1));
        for (int j = 0; j <= len2; j++) {
            matrix[i][j] = j;
        }
    }

    for (int i = 1; i <= len1; i++) {
        matrix[i][0] = i;
    }

    for (int j = 1; j <= len2; j++) {
        matrix[0][j] = j;
    }

    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            if (s1->str[i - 1] == s2->str[j - 1]) {
                matrix[i][j] = matrix[i - 1][j - 1];
            } else {
                matrix[i][j] = min(matrix[i - 1][j], matrix[i][j - 1]) + 1;
            }
        }
    }

    int distance = matrix[len1][len2];
    for (int i = 0; i <= len1; i++) {
        free(matrix[i]);
    }
    free(matrix);

    return distance;
}

int main() {
    string_t s1, s2;
    s1.str = "kitten";
    s1.len = strlen(s1.str);
    s2.str = "sitting";
    s2.len = strlen(s2.str);

    int distance = levenshtein_distance(&s1, &s2);

    printf("Levenshtein distance between \"%s\" and \"%s\": %d\n", s1.str, s2.str, distance);

    return 0;
}