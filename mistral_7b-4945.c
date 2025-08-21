//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

void print_matrix(int dist[][MAX_LENGTH], int len1, int len2) {
    int i, j;
    printf("\nDistance matrix:\n");
    for (i = 0; i <= len1; i++) {
        printf("%2d ", i);
    }
    for (j = 0; j <= len2; j++) {
        printf("%2d ", j);
    }
    printf("\n");

    for (i = 0; i <= len1; i++) {
        printf("%2d ", i);
        for (j = 0; j <= len2; j++) {
            printf("%2d ", dist[i][j]);
        }
        printf("\n");
    }
}

int min(int a, int b, int c) {
    if (a <= b && a <= c) {
        return a;
    } else if (b <= a && b <= c) {
        return b;
    } else {
        return c;
    }
}

int levenshtein_distance(char *str1, char *str2, int len1, int len2) {
    int dist[MAX_LENGTH][MAX_LENGTH];

    for (int i = 0; i <= len1; i++) {
        dist[i][0] = i;
    }

    for (int j = 0; j <= len2; j++) {
        dist[0][j] = j;
    }

    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            dist[i][j] = min(dist[i - 1][j] + 1, dist[i][j - 1] + 1, dist[i - 1][j - 1] + (str1[i - 1] != str2[j - 1] ? 1 : 0));
        }
    }

    return dist[len1][len2];
}

int main() {
    char str1[MAX_LENGTH] = "kitten";
    char str2[MAX_LENGTH] = "sitting";

    int len1 = strlen(str1);
    int len2 = strlen(str2);

    printf("String 1: %s\n", str1);
    printf("String 2: %s\n", str2);

    int dist = levenshtein_distance(str1, str2, len1, len2);

    printf("Levenshtein Distance: %d\n", dist);

    int dist_matrix[MAX_LENGTH][MAX_LENGTH];
    memset(dist_matrix, 0, sizeof(dist_matrix));

    print_matrix(dist_matrix, len1, len2);

    for (int i = 0; i <= len1; i++) {
        for (int j = 0; j <= len2; j++) {
            dist_matrix[i][j] = i > len1 || j > len2 ? 0 : levenshtein_distance(str1, str2, i, j);
        }
    }

    print_matrix(dist_matrix, len1, len2);

    return 0;
}