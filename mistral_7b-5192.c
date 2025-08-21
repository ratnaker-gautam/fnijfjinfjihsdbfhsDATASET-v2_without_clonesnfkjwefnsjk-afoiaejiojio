//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100
#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct {
    int len[MAX_LENGTH];
    int dp[MAX_LENGTH][MAX_LENGTH];
} levenshtein_matrix;

void init_matrix(levenshtein_matrix *mat, int str1_len, int str2_len) {
    int i, j;

    for (i = 0; i <= str1_len; i++) {
        mat->len[i] = i;
        for (j = 0; j <= str2_len; j++) {
            mat->dp[i][j] = i;
        }
    }
}

int min_del_ins(int cost, int prev, int curr, int next, int str1_len, int str2_len) {
    int result = cost;

    result = MIN(result, prev + 1);
    result = MIN(result, curr + 1);
    result = MIN(result, next + 1);

    return result;
}

int calculate_levenshtein_distance(char *str1, char *str2, int str1_len, int str2_len) {
    levenshtein_matrix mat;
    int i, j;

    init_matrix(&mat, str1_len, str2_len);

    for (i = 0; i <= str1_len; i++) {
        for (j = 0; j <= str2_len; j++) {
            if (i == 0) {
                mat.dp[i][j] = j;
            } else if (j == 0) {
                mat.dp[i][j] = i;
            } else if (tolower(str1[i - 1]) == tolower(str2[j - 1])) {
                mat.dp[i][j] = mat.len[i - 1];
            } else {
                int cost = 1;
                int prev = mat.dp[i - 1][j];
                int curr = mat.dp[i][j - 1];
                int next = mat.dp[i - 1][j - 1];

                mat.dp[i][j] = min_del_ins(cost, prev, curr, next, str1_len, str2_len);
            }
        }
    }

    return mat.dp[str1_len][str2_len];
}

int main() {
    char str1[MAX_LENGTH] = "kitten";
    char str2[MAX_LENGTH] = "sitting";
    int str1_len = strlen(str1);
    int str2_len = strlen(str2);

    printf("Levenshtein Distance between %s and %s is %d.\n", str1, str2, calculate_levenshtein_distance(str1, str2, str1_len, str2_len));

    return 0;
}