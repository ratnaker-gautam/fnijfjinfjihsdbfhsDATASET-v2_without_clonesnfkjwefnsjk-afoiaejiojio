//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LENGTH 100

typedef struct {
    int matrix[MAX_LENGTH][MAX_LENGTH];
    int len1;
    int len2;
} levenshtein_distance;

void init_matrix(levenshtein_distance *ld) {
    int i, j;

    for (i = 0; i <= ld->len1; i++) {
        ld->matrix[i][0] = i;
    }

    for (j = 0; j <= ld->len2; j++) {
        ld->matrix[0][j] = j;
    }
}

void fill_matrix(levenshtein_distance *ld, char *str1, char *str2) {
    int i, j;

    ld->len1 = strlen(str1);
    ld->len2 = strlen(str2);

    init_matrix(ld);

    for (i = 1; i <= ld->len1; i++) {
        for (j = 1; j <= ld->len2; j++) {
            if (str1[i - 1] == str2[j - 1]) {
                ld->matrix[i][j] = ld->matrix[i - 1][j - 1];
            } else {
                ld->matrix[i][j] = 1 + min(min(ld->matrix[i - 1][j], ld->matrix[i][j - 1]), ld->matrix[i - 1][j - 1]);
            }
        }
    }
}

int min(int a, int b) {
    return (a < b) ? a : b;
}

void print_matrix(levenshtein_distance *ld) {
    int i, j;

    for (i = 0; i <= ld->len1; i++) {
        for (j = 0; j <= ld->len2; j++) {
            printf("%2d ", ld->matrix[i][j]);
        }
        printf("\n");
    }
}

void calculate_distance(char *str1, char *str2) {
    levenshtein_distance ld;

    fill_matrix(&ld, str1, str2);
    printf("Levenshtein Distance: %d\n", ld.matrix[ld.len1][ld.len2]);
    print_matrix(&ld);
}

int main() {
    char str1[MAX_LENGTH] = "kitten";
    char str2[MAX_LENGTH] = "sitting";

    calculate_distance(str1, str2);

    char str3[MAX_LENGTH] = "programming";
    char str4[MAX_LENGTH] = "algorithm";

    calculate_distance(str3, str4);

    char str5[MAX_LENGTH] = "creative";
    char str6[MAX_LENGTH] = "original";

    calculate_distance(str5, str6);

    return 0;
}