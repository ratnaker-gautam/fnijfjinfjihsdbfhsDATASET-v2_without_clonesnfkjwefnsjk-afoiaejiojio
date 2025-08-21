//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LENGTH 100

void print_matrix(int dist[][MAX_STR_LENGTH], int size1, int size2) {
    int i, j;

    printf("\nLevenshtein Distance Matrix:\n");

    for (i = 0; i <= size1; i++) {
        printf(" %2d", i);
    }
    printf("\n");

    for (i = 0; i <= size1; i++) {
        printf("-------------------");
    }
    printf("\n");

    for (i = 0; i <= size1; i++) {
        printf("| %2d", i);
        for (j = 0; j <= size2; j++) {
            printf(" %2d", dist[i][j]);
        }
        printf("|\n");
    }
}

int calculate_levenshtein_distance(char str1[], char str2[], int len1, int len2) {
    int dist[len1 + 1][len2 + 1];

    int i, j;

    for (i = 0; i <= len1; i++) {
        dist[i][0] = i;
    }

    for (j = 0; j <= len2; j++) {
        dist[0][j] = j;
    }

    for (i = 1; i <= len1; i++) {
        for (j = 1; j <= len2; j++) {
            dist[i][j] = (str1[i - 1] == str2[j - 1])
                            ? dist[i - 1][j - 1]
                            : 1 + min(min(dist[i - 1][j], dist[i][j - 1]), dist[i - 1][j - 1]);
        }
    }

    return dist[len1][len2];
}

int min(int x, int y) {
    return (x < y) ? x : y;
}

int main() {
    char str1[MAX_STR_LENGTH], str2[MAX_STR_LENGTH];
    int len1, len2, dist;

    printf("Enter first string: ");
    scanf("%s", str1);
    len1 = strlen(str1);

    printf("Enter second string: ");
    scanf("%s", str2);
    len2 = strlen(str2);

    dist = calculate_levenshtein_distance(str1, str2, len1, len2);

    printf("Levenshtein Distance = %d\n", dist);

    int matrix[len1 + 1][len2 + 1];
    memcpy(matrix, dist, sizeof(matrix));
    print_matrix(matrix, len1, len2);

    return 0;
}