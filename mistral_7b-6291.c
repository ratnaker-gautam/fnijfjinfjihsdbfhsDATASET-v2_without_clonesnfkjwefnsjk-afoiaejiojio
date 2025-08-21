//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100

void print_array(int *arr, int len) {
    int i;
    printf("[");
    for (i = 0; i < len; i++) {
        printf("%d", arr[i]);
        if (i != len - 1)
            printf(", ");
    }
    printf("]\n");
}

int min(int a, int b, int c) {
    if (a <= b && a <= c)
        return a;
    if (b <= a && b <= c)
        return b;
    return c;
}

int levenshtein_distance(char *str1, char *str2, int len1, int len2) {
    int i, j, cost, dist;

    int **dp = malloc(sizeof(int *) * (len1 + 1));
    for (i = 0; i <= len1; i++) {
        dp[i] = malloc(sizeof(int) * (len2 + 1));
    }

    for (i = 0; i <= len1; i++) {
        for (j = 0; j <= len2; j++) {
            if (i == 0)
                dp[i][j] = j;
            else if (j == 0)
                dp[i][j] = i;
            else if (str1[i - 1] == str2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                cost = str1[i - 1] != str2[j - 1] ? 1 : 2; // 1 for substitution, 2 for insertion/deletion
                dp[i][j] = min(dp[i - 1][j] + 1, dp[i][j - 1] + 1, dp[i - 1][j - 1] + cost);
            }
        }
    }

    print_array(dp[len1], len2 + 1);

    dist = dp[len1][len2];
    free_matrix(dp, len1 + 1);

    return dist;
}

void free_matrix(int **matrix, int rows) {
    int i;
    for (i = 0; i < rows; i++)
        free(matrix[i]);
    free(matrix);
}

int main() {
    char str1[MAX_STRING_LENGTH], str2[MAX_STRING_LENGTH];
    int len1, len2;

    printf("Enter the first string: ");
    scanf("%s", str1);
    len1 = strlen(str1);

    printf("Enter the second string: ");
    scanf("%s", str2);
    len2 = strlen(str2);

    int dist = levenshtein_distance(str1, str2, len1, len2);

    printf("Levenshtein Distance: %d\n", dist);

    return 0;
}