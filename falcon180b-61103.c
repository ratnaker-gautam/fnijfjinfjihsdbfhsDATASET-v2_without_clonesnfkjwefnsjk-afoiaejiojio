//Falcon-180B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

void levenshtein_distance(char* str1, char* str2, int* distance) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int matrix[MAX_LEN][MAX_LEN];
    memset(matrix, 0, sizeof(matrix));

    for (int i = 0; i <= len1; i++) {
        matrix[i][0] = i;
    }

    for (int j = 0; j <= len2; j++) {
        matrix[0][j] = j;
    }

    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            if (str1[i-1] == str2[j-1]) {
                matrix[i][j] = matrix[i-1][j-1];
            } else {
                matrix[i][j] = matrix[i-1][j] + 1;
            }
        }
    }

    *distance = matrix[len1][len2];
}

int main(int argc, char* argv[]) {
    char str1[MAX_LEN];
    char str2[MAX_LEN];

    printf("Enter string 1: ");
    fgets(str1, MAX_LEN, stdin);
    printf("Enter string 2: ");
    fgets(str2, MAX_LEN, stdin);

    int distance;
    levenshtein_distance(str1, str2, &distance);

    printf("Levenshtein distance between \"%s\" and \"%s\": %d\n", str1, str2, distance);

    return 0;
}